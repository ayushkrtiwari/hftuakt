#pragma once
// Challenge 01: Order Book
// Edit this file and solution.cpp to implement your solution.

#include <cstdint>
#include<cstddef>
#include <map>
#include <unordered_map>
#include<queue>
#include<functional>
#include<memory_resource>
#include<sys/mman.h>
#include<memory>
#include<memory_resource>

namespace hftu {

class OrderBook {
public:
    OrderBook():bid_quant(std::make_unique<int64_t[]>(1000001)),
    ask_quant(std::make_unique<int64_t[]>(1000001)),
    buffer_( std::make_unique_for_overwrite<std::byte[]>(1<<24) ),
    arena_(buffer_.get(),1<<24),
    pool_(&arena_),
    orders_(&pool_)
    
    {
        auto * raw = reinterpret_cast<volatile std::byte*> (buffer_.get());
        for(size_t i = 0;i< (1<<24);i+=4096) raw[i] = std::byte{0};
        orders_.reserve(1<<18);
    }

    
    // Add a new order. side: 0=buy(bid), 1=sell(ask)
    void add_order(uint64_t id, int side, int64_t price, int64_t quantity);

    // Cancel an order by ID. No-op if ID doesn't exist.
    void cancel_order(uint64_t id);

    // Return highest bid price, or 0 if no bids.
    int64_t best_bid() const ;

    // Return lowest ask price, or 0 if no asks.
    int64_t best_ask() const ;

private:
    // Replace these with your own data structures
    struct Order {
        int side;
        int64_t price;
        int64_t quantity;
    };

    std::unique_ptr<std::byte[]> buffer_;
    std::pmr::monotonic_buffer_resource arena_;
    std::pmr::unsynchronized_pool_resource pool_;

    std::pmr::unordered_map<uint64_t, Order> orders_;

    std::priority_queue<int64_t, std::vector<int64_t>, std::greater<>> asks_; // price -> total qty, descending
    std::priority_queue<int64_t> bids_;                  // price -> total qty, ascending

    std::unique_ptr<int64_t[]> bid_quant,ask_quant;

    
};

} // namespace hftu