#ifndef SERVO_PROTO_H
#define SERVO_PROTO_H

#include <stdint.h>

#define SERVO_MIN_PULSE_US  500U
#define SERVO_MAX_PULSE_US  2500U
#define SERVO_RX_BUF_SIZE   32U

void ServoProto_ResetIsr(void);
void ServoProto_OnRxByteIsr(uint8_t byte);
uint8_t ServoProto_TryParsePulse(uint16_t *out_pulse_us);

#endif /* SERVO_PROTO_H */
