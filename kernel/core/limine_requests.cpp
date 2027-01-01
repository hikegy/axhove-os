
#include "limine_requests.hpp"

extern "C" {

[[gnu::used, gnu::section(".limine_requests")]]
volatile uint64_t limine_base_revision[3] = {
    0xf9562b2d5c95a6c8,
    0x6a7b384944536bdc,
    3
};

[[gnu::used, gnu::aligned(8),
  gnu::section(".limine_requests")]]
volatile limine_framebuffer_request framebuffer_request = {
    {
        0xc7b1dd30df4c8b88,
        0x0a82e883a194f07b,
        0x9d5827dcd881dd75,
        0xa3148604f6fab11b
    },
    0,
    nullptr
};

}
