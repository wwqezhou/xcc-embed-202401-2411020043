#include "telemetry.h"
#include <stdio.h>
#include <string.h>

#define RING_SIZE 256U
#define LINE_SIZE 48U

static uint8_t ring[RING_SIZE];
static volatile unsigned head, tail, dropped;
static TelemetryPort port;

void Telemetry_Bind(const TelemetryPort *source)
{
    if (source) port = *source;
}

unsigned Telemetry_Pending(void) { return (head + RING_SIZE - tail) % RING_SIZE; }
uint32_t Telemetry_Dropped(void) { return dropped; }

/* Whole messages only: a line that does not fit is dropped, never truncated,
   so the PC never has to resynchronise in the middle of a message. */
static void push(const char *text, unsigned length)
{
    if (length + Telemetry_Pending() + 1U > RING_SIZE) {
        ++dropped;
        return;
    }
    for (unsigned i = 0; i < length; ++i) {
        ring[head] = (uint8_t)text[i];
        head = (head + 1U) % RING_SIZE;
    }
}

static void emit(const char *text)
{
    push(text, (unsigned)strlen(text));
}

void Telemetry_Flush(void)
{
    while (tail != head && port.write && (!port.ready || port.ready())) {
        port.write(ring[tail]);
        tail = (tail + 1U) % RING_SIZE;
    }
}

void Telemetry_Boot(unsigned version)
{
    char line[LINE_SIZE];
    snprintf(line, sizeof line, "BOOT,STATION,%u\n", version);
    emit(line);
}

void Telemetry_Env(uint32_t sequence, int temperature10, int humidity10)
{
    char line[LINE_SIZE];
    unsigned t = (unsigned)(temperature10 < 0 ? -temperature10 : temperature10);
    snprintf(line, sizeof line, "ENV,%lu,%s%u.%u,%u.%u,OK\n",
             (unsigned long)sequence, temperature10 < 0 ? "-" : "",
             t / 10U, t % 10U, humidity10 / 10U, humidity10 % 10U);
    emit(line);
}

void Telemetry_Error(unsigned code)
{
    char line[LINE_SIZE];
    snprintf(line, sizeof line, "ERR,DHT11,%u\n", code);
    emit(line);
}

void Telemetry_Ack(uint32_t bytes)
{
    char line[LINE_SIZE];
    snprintf(line, sizeof line, "ACK,%lu\n", (unsigned long)bytes);
    emit(line);
}

void Telemetry_Time(bool accepted)
{
    emit(accepted ? "TIME,OK\n" : "TIME,INVALID\n");
}
