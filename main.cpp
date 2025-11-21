#include <iostream>
#include <thread>
#include <vector>
#include <latch>
#include <syncstream>
#include <chrono>

using namespace std;

latch a_done(1);
latch b_done(1);
latch c_done(1);
latch d_done(1);
latch e_done(1);
latch f_done(1);
latch g_done(1);
latch h_done(1);
latch i_done(1);
latch j_done(1);
latch k_done(1);

void run_action(char name, int count) {
    for (int step = 1; step <= count; ++step) {
        this_thread::sleep_for(chrono::milliseconds(10));
        osyncstream(cout) << "from set " << name << " done actions " << step << "." << endl;
    }
}

void thread1_work() {
    run_action('b', 8);
    b_done.count_down();
    c_done.wait();
    run_action('f', 7);
    f_done.count_down();
}

void thread2_work() {
    run_action('c', 6);
    c_done.count_down();
    d_done.wait();
    run_action('h', 7);
    h_done.count_down();
    i_done.wait();
    run_action('k', 4);
    k_done.count_down();
}

void thread3_work() {
    run_action('a', 4);
    a_done.count_down();
    run_action('d', 6);
    d_done.count_down();
    run_action('g', 6);
    g_done.count_down();
    run_action('j', 9);
    j_done.count_down();
}

void thread4_work() {
    a_done.wait();
    run_action('e', 7);
    e_done.count_down();
    f_done.wait();
    run_action('i', 5);
    i_done.count_down();
}

int main() {
    osyncstream(cout) << "counting start" << endl;
    auto start_time = chrono::high_resolution_clock::now();

    std::thread t1(thread1_work);
    std::thread t2(thread2_work);
    std::thread t3(thread3_work);
    std::thread t4(thread4_work);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

    osyncstream(cout) << "counting end" << endl;

    return 0;
}