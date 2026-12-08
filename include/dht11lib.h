#pragma once

#include <cstdint>
#include "dht11pin.h"

namespace dht11lib
{
	bool checksumOk(std::uint8_t* frame); // Function to validate the checksum of the DHT11 data frame

	struct Reading {
		float temperature; // Temperature value in degrees Celsius
		float humidity; // Humidity value in percentage
	};

	bool decodeFrame(std::uint8_t* frame, Reading& out); // Function to decode the DHT11 data frame into temperature and humidity readings

	bool pulseToBit(int highMicros); // Function to convert the duration of a high pulse (in microseconds) into a binary bit (0 or 1)

	void packBits(const int* highTimes, std::uint8_t* frame); // Function to pack an array of high pulse durations into a DHT11 data frame

	int waitWhile(IPin& pin, bool level, std::uint8_t timeoutUs); // Function to wait while the pin is at a specified level, with a timeout in microseconds
}