
#pragma once

#include <stdint.h>

struct limine_framebuffer;

struct limine_framebuffer_response {
    uint64_t revision;
    uint64_t framebuffer_count;
    limine_framebuffer** framebuffers;
};

struct limine_framebuffer_request {
    uint64_t id[4];
    uint64_t revision;
    limine_framebuffer_response* response;
};

extern "C" {
    extern volatile uint64_t limine_base_revision[3];
    extern volatile limine_framebuffer_request
        framebuffer_request;
}
