#pragma once
#include <cstdint>

namespace dht11lib
{
	class IPin
	{
	public:
		virtual ~IPin() = default; // Virtual destructor for the interface class

		// Set the pin as an output pin
		virtual void setOutput() = 0; // Set the pin as an output pin
		virtual void setInput() = 0; // Set the pin as an input pin
		virtual void write(bool value) = 0; // Write a boolean value to the pin
		virtual bool read() = 0; // Read a boolean value from the pin
		virtual void delayMicros(std::uint32_t us) = 0; // Delay execution for a specified number of microseconds
		virtual void delayMillis(std::uint32_t ms) = 0; // Delay execution for a specified number of milliseconds
		virtual std::uint32_t micros() = 0; // Get the current time in microseconds
	};
}