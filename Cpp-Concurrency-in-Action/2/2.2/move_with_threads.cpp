/*
 * For move-only objects like std::unique_ptr<>, we can directly pass it in
std::thread with move semantics, eg:
 *
void process_big_obj(std::unique_ptr<big_obj>);

std::unique_ptr<big_obj> p ();
std::thread t(process_big_obj, std::move(p));
 * */

// NOTE: std::thread is also move-only object. COPY SEMANTICS ARE DISABLED!!
