#include <cstdio>
#include <cstdint>
#include <dht11lib.h>

class FakePin : public dht11lib::IPin
{
public:
    explicit FakePin(std::uint32_t highUntil) : highUntil_(highUntil) {}

    void setOutput() override {}
    void setInput() override {}
    void write(bool) override {}
    bool read() override { now_ += 1; return now_ < highUntil_; }
    void delayMicros(std::uint32_t us) override { now_ += us; }
    void delayMillis(std::uint32_t ms) override { now_ += ms * 1000; }
    std::uint32_t micros() override { return now_; }

private:
    std::uint32_t highUntil_;
    std::uint32_t now_ = 0;   // the fake clock
};

int main() {
	// Test frames for checksum validation
    std::uint8_t f1[5] = {55, 0, 24, 0, 79};
    std::uint8_t f2[5] = {55, 0, 24, 0, 80};
    std::uint8_t f3[5] = {200, 0, 100, 0, 44};
    std::uint8_t f4[5] = {40, 5, 3, 2, 50};

	// Validate checksums for the test frames
    std::printf("Checksum validation:\n");
    std::printf("%s\n", dht11lib::checksumOk(f1) ? "ok" : "bad");
    std::printf("%s\n", dht11lib::checksumOk(f2) ? "ok" : "bad");
    std::printf("%s\n", dht11lib::checksumOk(f3) ? "ok" : "bad");
    std::printf("%s\n", dht11lib::checksumOk(f4) ? "ok" : "bad");
    std::printf("\n");

	// Test decoding of a valid frame
    std::uint8_t good[5] = { 40, 5, 3, 2, 50 };
    dht11lib::Reading r;

	if (dht11lib::decodeFrame(good, r)) // Decode the good frame and check if successful
    {
        std::printf("humidity %.1f, temperature %.1f\n", r.humidity, r.temperature);
    }
	else // If decoding fails, print an error message
    {
        std::printf("decode failed\n");
    }
	if (!dht11lib::decodeFrame(f2, r)) // Attempt to decode a bad frame and check if it fails
    {
        std::printf("bad frame rejected\n");
    }

	// Test pulse to bit conversion
    std::printf("%d %d\n", dht11lib::pulseToBit(27), dht11lib::pulseToBit(70));

	// Test packing of bits into a frame
	std::uint8_t expected[5] = { 55, 0, 24, 0, 79 };
    int pulses[40];
    for (int i = 0; i < 40; i++)
    {
		int bit = (expected[i / 8] >> (7 - (i % 8))) & 1; // Extract the bit from the expected frame
        pulses[i] = bit ? 70 : 27;
	}
	// Pack the pulses into a result frame and print the result
	std::uint8_t result[5];
	dht11lib::packBits(pulses, result); // Pack the pulses into a result frame
    for (int i = 0; i < 5; i++)
    {
        std::printf("%d ", result[i]);
    }
    std::printf("\n");

    return 0;
}