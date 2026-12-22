#pragma once
#include <stdint.h>
#include <string.h>
#define HIGH 1
#define LOW 0
#define INPUT 1
#define OUTPUT 3
void digitalWrite(uint8_t pin, uint8_t v);
void pinMode(uint8_t pin, uint8_t mode);
