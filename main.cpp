#include <cstdint>
#include <iomanip>
#include <iostream>
#include "memory_controller.h"
using namespace sc_core;

// Test initiator: issues transactions and verifies data and responses.
struct Initiator : sc_module {
    tlm_utils::simple_initiator_socket<Initiator> socket;
    int checks = 0, errors = 0;

    SC_CTOR(Initiator) : socket("socket") { SC_THREAD(run); }

    tlm::tlm_response_status access(tlm::tlm_command cmd, uint64_t addr, uint32_t& value) {
        tlm::tlm_generic_payload trans;
        sc_time delay = SC_ZERO_TIME;
        trans.set_command(cmd);
        trans.set_address(addr);
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&value));
        trans.set_data_length(4);
        trans.set_streaming_width(4);
        trans.set_byte_enable_ptr(nullptr);
        trans.set_dmi_allowed(false);
        trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

        socket->b_transport(trans, delay);
        wait(delay);

        std::cout << "@" << sc_time_stamp() << "  "
                  << (cmd == tlm::TLM_READ_COMMAND ? "READ " : cmd == tlm::TLM_WRITE_COMMAND ? "WRITE" : "OTHER")
                  << " addr=0x" << std::hex << addr << " data=0x" << value << std::dec
                  << "  " << trans.get_response_string() << std::endl;
        return trans.get_response_status();
    }

    void check(bool ok) { ++checks; if (!ok) { ++errors; std::cout << "  ^ FAIL" << std::endl; } }

    void run() {
        uint32_t v;
        for (uint32_t i = 0; i < 8; ++i) {          // write a pattern
            v = 0xA000 + i;
            check(access(tlm::TLM_WRITE_COMMAND, i * 4, v) == tlm::TLM_OK_RESPONSE);
        }
        for (uint32_t i = 0; i < 8; ++i) {          // read it back
            v = 0;
            check(access(tlm::TLM_READ_COMMAND, i * 4, v) == tlm::TLM_OK_RESPONSE && v == 0xA000 + i);
        }
        v = 0x1234;                                 // last valid word
        check(access(tlm::TLM_WRITE_COMMAND, Memory::SIZE - 4, v) == tlm::TLM_OK_RESPONSE);
        check(access(tlm::TLM_WRITE_COMMAND, Memory::SIZE - 2, v) == tlm::TLM_ADDRESS_ERROR_RESPONSE);
        check(access(tlm::TLM_READ_COMMAND, 5000, v) == tlm::TLM_ADDRESS_ERROR_RESPONSE);
        check(access(tlm::TLM_IGNORE_COMMAND, 0, v) == tlm::TLM_COMMAND_ERROR_RESPONSE);

        std::cout << "Checks: " << checks << ", Errors: " << errors << std::endl;
        std::cout << (errors ? "TEST FAILED" : "TEST PASSED") << std::endl;
    }
};

int sc_main(int, char*[]) {
    Initiator initiator("initiator");
    MemoryController controller("controller");
    Memory memory("memory");
    initiator.socket.bind(controller.target_socket);
    controller.mem_socket.bind(memory.socket);
    sc_start();
    std::cout << "Reads=" << controller.reads << " Writes=" << controller.writes
              << " Rejected=" << controller.rejected << std::endl;
    return initiator.errors ? 1 : 0;
}
