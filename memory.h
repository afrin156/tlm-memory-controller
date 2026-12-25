#ifndef MEMORY_H
#define MEMORY_H
#include <cstring>
#include <systemc>
#include <tlm>
#include <tlm_utils/simple_target_socket.h>

// Byte-addressable storage (TLM target).
struct Memory : sc_core::sc_module {
    static const unsigned SIZE = 1024;
    tlm_utils::simple_target_socket<Memory> socket;

    SC_CTOR(Memory) : socket("socket") {
        socket.register_b_transport(this, &Memory::b_transport);
        std::memset(data, 0, SIZE);
    }

    void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
        unsigned char* store = data + trans.get_address();  // checked by controller
        if (trans.is_read())
            std::memcpy(trans.get_data_ptr(), store, trans.get_data_length());
        else
            std::memcpy(store, trans.get_data_ptr(), trans.get_data_length());
        delay += sc_core::sc_time(20, sc_core::SC_NS);       // array access time
        trans.set_response_status(tlm::TLM_OK_RESPONSE);
    }

private:
    unsigned char data[SIZE];
};
#endif
