#pragma once

#include <stdint.h>

// Minimal Limine protocol declarations used by KIX OS.
// Protocol reference: https://github.com/Limine-Bootloader/limine-protocol

#define KIX_LIMINE_COMMON_MAGIC 0xc7b1dd30df4c8b88ULL, 0x0a82e883a194f07bULL

struct limine_base_revision_request {
    uint64_t id[3];
};

struct limine_bootloader_info_response {
    uint64_t revision;
    char* name;
    char* version;
};

struct limine_bootloader_info_request {
    uint64_t id[4];
    uint64_t revision;
    limine_bootloader_info_response* response;
};

#define KIX_LIMINE_REQUESTS_START { \
    0xf6b8f4b39de7d1aeULL, 0xfab91a6940fcb9cfULL, \
    0x785c6ed015d3e316ULL, 0x181e920a7852b9d9ULL \
}

#define KIX_LIMINE_REQUESTS_END { \
    0xadc0e0531bb10d03ULL, 0x9572709f31764c62ULL \
}

#define KIX_LIMINE_BASE_REVISION { \
    0xf9562b2d5c95a6c8ULL, 0x6a7b384944536bdcULL, 3ULL \
}

#define KIX_LIMINE_BOOTLOADER_INFO_ID { \
    KIX_LIMINE_COMMON_MAGIC, \
    0xf55038d8e2a1202fULL, 0x279426fcf5f59740ULL \
}

extern "C" {
__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start[4] = KIX_LIMINE_REQUESTS_START;

__attribute__((used, section(".limine_requests")))
static volatile limine_base_revision_request limine_base_revision =
    { KIX_LIMINE_BASE_REVISION };

__attribute__((used, section(".limine_requests")))
static volatile limine_bootloader_info_request limine_bootloader_info_request =
    { KIX_LIMINE_BOOTLOADER_INFO_ID, 0, nullptr };

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end[2] = KIX_LIMINE_REQUESTS_END;
}
