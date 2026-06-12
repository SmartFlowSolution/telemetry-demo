#include "service/ThreadSafeQueue.hpp"

#include <cassert>
#include <thread>

int main()
{
    ThreadSafeQueue<int> queue(2);
    assert(queue.push(1));
    assert(queue.push(2));
    assert(!queue.push(3));

    auto first = queue.pop();
    assert(first && *first == 1);

    std::thread closer([&queue] {
        queue.close();
    });
    closer.join();

    auto second = queue.pop();
    assert(second && *second == 2);

    auto empty = queue.pop();
    assert(!empty);
}
