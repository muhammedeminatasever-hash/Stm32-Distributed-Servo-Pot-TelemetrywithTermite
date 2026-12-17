#include "servo_proto.h"
#include "stm32f0xx_hal.h"
#include <stdlib.h>
#include <string.h>

static char isr_buf[SERVO_RX_BUF_SIZE];
static uint8_t isr_idx = 0U;

static volatile char ready_line[SERVO_RX_BUF_SIZE];
static volatile uint8_t line_ready = 0U;

void ServoProto_ResetIsr(void)
{
    isr_idx = 0U;
}

void ServoProto_OnRxByteIsr(uint8_t byte)
{
    if ((byte == (uint8_t)'\n') || (byte == (uint8_t)'\r'))
    {
        if (isr_idx > 0U)
        {
            for (uint8_t i = 0U; i < isr_idx; i++)
            {
                ready_line[i] = isr_buf[i];
            }
            ready_line[isr_idx] = '\0';
            line_ready = 1U;
            isr_idx = 0U;
        }
        return;
    }

    if (isr_idx < (uint8_t)(SERVO_RX_BUF_SIZE - 1U))
    {
        isr_buf[isr_idx++] = (char)byte;
    }
    else
    {
        /* Drop oversized frame cleanly instead of overflowing buffer */
        isr_idx = 0U;
    }
}

uint8_t ServoProto_TryParsePulse(uint16_t *out_pulse_us)
{
    char local_line[SERVO_RX_BUF_SIZE];

    if ((out_pulse_us == NULL) || (line_ready == 0U))
    {
        return 0U;
    }

    __disable_irq();
    for (uint8_t i = 0U; i < SERVO_RX_BUF_SIZE; i++)
    {
        local_line[i] = ready_line[i];
        if (local_line[i] == '\0')
        {
            break;
        }
    }
    local_line[SERVO_RX_BUF_SIZE - 1U] = '\0';
    line_ready = 0U;
    __enable_irq();

    const char *p = local_line;
    if (strncmp(p, "PWM:", 4U) == 0)
    {
        p += 4U;
    }

    char *endptr = NULL;
    long val = strtol(p, &endptr, 10);
    if ((endptr == p) || (*endptr != '\0'))
    {
        return 0U;
    }

    if ((val < (long)SERVO_MIN_PULSE_US) || (val > (long)SERVO_MAX_PULSE_US))
    {
        return 0U;
    }

    *out_pulse_us = (uint16_t)val;
    return 1U;
}
