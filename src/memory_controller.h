#ifndef MEMORY_CONTROLLER_H
#define MEMORY_CONTROLLER_H
#include <tlm_utils/simple_initiator_socket.h>
#include "memory.h"

// Validates each request, adds controller latency and forwards it to memory.
struct MemoryController : sc_core::sc_module {
    tlm_utils::simple_target_socket<MemoryController> target_socket;
    tlm_utils::simple_initiator_socket<MemoryController> mem_socket;
    unsigned reads = 0, writes = 0, rejected = 0;

    SC_CTOR(MemoryController) : target_socket("target_socket"), mem_socket("mem_socket") {
        target_socket.register_b_transport(this, &MemoryController::b_transport);
    }

    void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
        delay += sc_core::sc_time(5, sc_core::SC_NS);        // decode latency
        const tlm::tlm_response_status status = validate(trans);
        if (status != tlm::TLM_OK_RESPONSE) {
            ++rejected;
            trans.set_response_status(status);
            return;
        }
        if (trans.is_read()) ++reads; else ++writes;
        mem_socket->b_transport(trans, delay);
    }

private:
    tlm::tlm_response_status validate(const tlm::tlm_generic_payload& t) const {
        if (!t.is_read() && !t.is_write()) return tlm::TLM_COMMAND_ERROR_RESPONSE;
        const sc_dt::uint64 addr = t.get_address();
        const unsigned len = t.get_data_length();
        if (len == 0 || len > Memory::SIZE || !t.get_data_ptr())
            return tlm::TLM_BURST_ERROR_RESPONSE;
        if (addr > Memory::SIZE - len) return tlm::TLM_ADDRESS_ERROR_RESPONSE;
        if (t.get_byte_enable_ptr()) return tlm::TLM_BYTE_ENABLE_ERROR_RESPONSE;
        if (t.get_streaming_width() < len) return tlm::TLM_BURST_ERROR_RESPONSE;
        return tlm::TLM_OK_RESPONSE;
    }
};
#endif
