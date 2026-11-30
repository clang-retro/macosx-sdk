// Uses libc++: strings, containers, threads and exceptions.
#include <cstdio>
#include <map>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

// Throw an exception, catch it and give its message.
static std::string catch_one() {
  try {
    throw std::runtime_error("caught");
  } catch (const std::exception &e) {
    return e.what();
  }
}

// Run the checks and print the results.
int main() {
  std::map<std::string, int> m{{"a", 1}, {"b", 2}};
  std::vector<int> v(4, 2);
  std::mutex mu;
  int sum = 0;
  std::thread t([&] {
    std::lock_guard<std::mutex> g(mu);
    for (int x : v)
      sum += x;
  });
  t.join();
  std::printf("%zu %d %s\n", m.size(), sum, catch_one().c_str());
  return 0;
}
