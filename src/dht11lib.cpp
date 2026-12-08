#include "dht11lib.h"
#include "dht11pin.h"

using namespace dht11lib;

namespace dht11lib
{
	bool checksumOk(std::uint8_t* frame) // Checksum validation function
	{
		std::uint8_t sum = 0;

		for (int i = 0; i < 4; i++) // Sum the first four bytes of the frame
		{
			sum += frame[i]; // Add each byte to the sum
		}

		return sum == frame[4]; // Return true if the sum matches the checksum byte, false otherwise
	}

	bool decodeFrame(std::uint8_t* frame, Reading& out)
	{
		if (!checksumOk(frame)) return false; // If the checksum is not valid, return false

		out.humidity = static_cast<float>(frame[0]) + static_cast<float>(frame[1]) / 10.0f; // Assign the humidity value from the first two bytes of the frame
		out.temperature = static_cast<float>(frame[2]) + static_cast<float>(frame[3]) / 10.0f; // Assign the temperature value from the third and fourth bytes of the frame

		return true;
	}

	bool pulseToBit(int highMicros) // Convert the duration of a high pulse (in microseconds) into a binary bit (0 or 1)
	{
		return highMicros > 40;
	}

	void packBits(const int* highTimes, std::uint8_t* frame) // Pack an array of high pulse durations into a DHT11 data frame
	{
		for (int i = 0; i < 5; i++) frame[i] = 0; // Initialize the frame to zero

		for (int i = 0; i < 40; i++)
		{
			frame[i / 8] = static_cast<std::uint8_t>(frame[i / 8] * 2 + pulseToBit(highTimes[i]));
		}
	}

	int waitWhile(IPin& pin, bool level, std::uint8_t timeoutUs)
	{
		std::uint32_t start = pin.micros();

		while (pin.read() == level)
		{
			if (pin.micros() - start >= timeoutUs)
			{
				return -1; // Timeout occurred
			}
		}

		return static_cast<int>(pin.micros() - start); // Return the elapsed time in microseconds
	}
}