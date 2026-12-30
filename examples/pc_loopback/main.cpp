#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "bridge_protocol.hpp"

#define FIFO_SIZE 128

typedef struct {
    uint8_t data[FIFO_SIZE];
    size_t size;
} fifo_t;

static fifo_t fifo_a;
static fifo_t fifo_b;

static bridgeProtocol device_a;
static bridgeProtocol device_b;

// Virtual FIFO
static int fifo_read(fifo_t* fifo, uint8_t* buf, size_t size) {
    if (size > fifo->size)
        size = fifo->size;

    memcpy(buf, fifo->data, size);
    memmove(fifo->data, fifo->data + size, fifo->size - size);
    fifo->size -= size;

    return size;
}

static int fifo_write(fifo_t* fifo, const uint8_t* data, size_t size) {
    if (size > FIFO_SIZE - fifo->size)
        size = FIFO_SIZE - fifo->size;

    memcpy(fifo->data + fifo->size, data, size);
    fifo->size += size;

    return size;
}

// Device A transport
static int a_readable(void) {
    return fifo_a.size;
}

static int a_read(uint8_t* buf, size_t size) {
    return fifo_read(&fifo_a, buf, size);
}

static int a_writable(void) {
    return FIFO_SIZE - fifo_b.size;
}

static int a_write(const uint8_t* data, size_t size) {
    return fifo_write(&fifo_b, data, size);
}

// Device B transport
static int b_readable(void) {
    return fifo_b.size;
}

static int b_read(uint8_t* buf, size_t size) {
    return fifo_read(&fifo_b, buf, size);
}

static int b_writable(void) {
    return FIFO_SIZE - fifo_a.size;
}

static int b_write(const uint8_t* data, size_t size) {
    return fifo_write(&fifo_a, data, size);
}

// Command handlers
static void a_handler(const bridge_msg_t* msg) {
    printf("A: received command 0x%02X\n", (unsigned)msg->cmd);
}

static void b_handler(const bridge_msg_t* msg) {
    printf("B: received command 0x%02X\n", (unsigned)msg->cmd);

    device_b.send(0x02, 0, NULL);
}

int main(void) {
    device_a.init();
    device_b.init();

    bridge_transport_t transport_a = {
        a_readable, a_read, a_writable, a_write
    };

    bridge_transport_t transport_b = {
        b_readable, b_read, b_writable, b_write
    };

    device_a.set_transport_handler(&transport_a);
    device_b.set_transport_handler(&transport_b);

    device_a.set_cmd_handler(a_handler);
    device_b.set_cmd_handler(b_handler);

    uint8_t payload[] = {0x12, 0x34, 0x56};

    device_a.send(0x01, sizeof(payload), payload);

    for (int i = 0; i < 10; i++) {
        device_a.process_io();
        device_b.process_io();

        device_a.dispatch_rx();
        device_b.dispatch_rx();
    }

    return 0;
}
