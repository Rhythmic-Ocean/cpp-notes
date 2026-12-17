// For cases where we have to do things that are unsafe in multi threaded env
// relatively rarely
// The example below is of dns caching. Reading the cache is a very frequent
// operation and very safe but very rarely we need to update cache entires which
// is thread unsafe. We don't wanna make both read and write operation blocking,
// but we do wanna block both read and write when write is going on. We use
// std::shared_mutex for this
#include <map>
#include <shared_mutex>
#include <string>
class dns_entry {};
class dns_cache {
  std::map<std::string, dns_entry> entries;
  mutable std::shared_mutex entry_mutex;

  dns_entry find_entry(std::string domain) {
    std::shared_lock<std::shared_mutex> lk(entry_mutex);
    auto it = entries.find(domain);
    return (it == entries.end()) ? dns_entry() : it->second;
  }

  void update_or_add_dns(std::string const &domain,
                         dns_entry const &dns_details) {
    std::lock_guard<std::shared_mutex> lk(entry_mutex);
    entries[domain] = dns_details;
  }
};
