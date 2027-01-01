#include "limine_requests.hpp"

extern "C" {

[[gnu::used, gnu::aligned(8), gnu::section(".limine_requests_start")]]
volatile uint64_t limine_requests_start_marker[4] = {
    0xf6b8f4b39de7d1ae,
    0xfab91a6940fcb9cf,
    0x785c6ed015d3e316,
    0x181e920a7852b9d9
};

[[gnu::used, gnu::aligned(8), gnu::section(".limine_requests")]]
volatile uint64_t limine_base_revision[3] = {
    0xf9562b2d5c95a6c8,
    0x6a7b384944536bdc,
    3
};

[[gnu::used, gnu::aligned(8), gnu::section(".limine_requests")]]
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

[[gnu::used, gnu::aligned(8), gnu::section(".limine_requests_end")]]
volatile uint64_t limine_requests_end_marker[2] = {
    0xadc0e0531bb10d03,
    0x9572709f31764c62
};

}
