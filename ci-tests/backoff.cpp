// Small dependency-free Windows CI regression harness for the exact
// ExponentialBackoff implementation packaged into Chatterino.
#include "util/ExponentialBackoff.hpp"

#include <chrono>
#include <iostream>

int main()
{
    using chatterino::ExponentialBackoff;
    using milliseconds = std::chrono::milliseconds;

    ExponentialBackoff<3> normal(milliseconds{10});
    if (normal.next() != milliseconds{10} ||
        normal.next() != milliseconds{20} ||
        normal.next() != milliseconds{40} ||
        normal.next() != milliseconds{40})
    {
        std::cerr << "normal backoff progression failed\n";
        return 1;
    }

    normal.reset();
    if (normal.next() != milliseconds{10})
    {
        std::cerr << "reset failed\n";
        return 1;
    }

    ExponentialBackoff<4> saturated(milliseconds::max() / 2);
    if (saturated.next() != milliseconds::max() / 2 ||
        saturated.next() != milliseconds::max() - milliseconds{1} ||
        saturated.next() != milliseconds::max() ||
        saturated.next() != milliseconds::max())
    {
        std::cerr << "saturation failed\n";
        return 1;
    }

    ExponentialBackoff<128> manySteps(milliseconds{1});
    for (unsigned i = 0; i != 200; ++i)
    {
        auto delay = manySteps.next();
        if (delay.count() <= 0 || delay > milliseconds::max())
        {
            std::cerr << "large step count failed\n";
            return 1;
        }
    }

    std::cout << "Backoff regression checks passed\n";
    return 0;
}
