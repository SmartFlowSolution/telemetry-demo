#include "InterviewEasterEgg.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

namespace {

class EmptyClass {};

struct TelemetryPacket {
    std::uint32_t sequence;
    double value;
    std::uint8_t flags;
};

struct PackedTelemetryPacket {
    std::uint32_t sequence;
    std::uint8_t flags;
    double value;
};

class ScopedInterviewResource {
public:
    explicit ScopedInterviewResource(std::string name) : name_(std::move(name))
    {
        std::cout << "RAII acquire: " << name_ << "\n";
    }

    ~ScopedInterviewResource()
    {
        std::cout << "RAII release: " << name_ << "\n";
    }

    ScopedInterviewResource(const ScopedInterviewResource &) = delete;
    ScopedInterviewResource &operator=(const ScopedInterviewResource &) = delete;

private:
    std::string name_;
};

void print_memory_demo()
{
    int stack_value = 42;
    auto heap_value = std::make_unique<int>(84);
    std::vector<int> vector_values{1, 2, 3};

    std::cout << "\n[stack vs heap]\n";
    std::cout << "stack int address:        " << static_cast<const void *>(&stack_value) << "\n";
    std::cout << "heap int address:         " << static_cast<const void *>(heap_value.get()) << "\n";
    std::cout << "vector object address:    " << static_cast<const void *>(&vector_values) << "\n";
    std::cout << "vector buffer address:    " << static_cast<const void *>(vector_values.data()) << "\n";
    std::cout << "note: addresses are process-specific; the point is ownership/lifetime, not magic numbers.\n";
}

void print_layout_demo()
{
    std::cout << "\n[type layout on this processor/compiler]\n";
    std::cout << "sizeof(void*):                 " << sizeof(void *) << "\n";
    std::cout << "sizeof(std::size_t):           " << sizeof(std::size_t) << "\n";
    std::cout << "sizeof(EmptyClass):            " << sizeof(EmptyClass) << "\n";
    std::cout << "alignof(TelemetryPacket):      " << alignof(TelemetryPacket) << "\n";
    std::cout << "sizeof(TelemetryPacket):       " << sizeof(TelemetryPacket) << "\n";
    std::cout << "  offset sequence:             " << offsetof(TelemetryPacket, sequence) << "\n";
    std::cout << "  offset value:                " << offsetof(TelemetryPacket, value) << "\n";
    std::cout << "  offset flags:                " << offsetof(TelemetryPacket, flags) << "\n";
    std::cout << "sizeof(PackedTelemetryPacket): " << sizeof(PackedTelemetryPacket) << "\n";
    std::cout << "trivially copyable packet:     " << std::boolalpha
              << std::is_trivially_copyable<TelemetryPacket>::value << "\n";
}

void print_favorite_questions()
{
    std::cout << "\n[classic-but-sometimes-useful interview questions]\n";
    std::cout << "Q: Why is sizeof(empty class) not zero?\n";
    std::cout << "A: Distinct objects need distinct addresses, so the type gets at least one byte.\n\n";

    std::cout << "Q: Stack or heap?\n";
    std::cout << "A: Prefer clear ownership and bounded lifetime. Storage location is a consequence, not a religion.\n\n";

    std::cout << "Q: malloc or new?\n";
    std::cout << "A: In C++, usually neither directly. Use RAII containers/smart pointers unless you really know why.\n\n";

    std::cout << "Q: virtual destructor?\n";
    std::cout << "A: If deleting through a base pointer is possible, yes. Otherwise do not add it mechanically everywhere.\n\n";

    std::cout << "Q: volatile for threads?\n";
    std::cout << "A: No. Use atomics, locks or a proper synchronization primitive.\n\n";

    std::cout << "Q: Can you optimize this without measuring?\n";
    std::cout << "A: I can guess, but guessing is not profiling.\n";
}

} // namespace

void print_interview_easter_egg()
{
    std::cout << "telemetry-demo interview easter egg\n";
    std::cout << "===================================\n";

    std::cout << "\n[RAII]\n";
    {
        ScopedInterviewResource resource("temporary file descriptor-ish thing");
        std::cout << "inside scope: resource is valid\n";
    }
    std::cout << "after scope: destructor already cleaned it up\n";

    print_memory_demo();
    print_layout_demo();
    print_favorite_questions();
}
