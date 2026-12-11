// Challenge 01: Order Book — Skeleton Implementation
// This is a naive reference. You can do much better!

#include "solution.h"

namespace hftu {

void OrderBook::add_order(uint64_t id, int side, int64_t price, int64_t quantity) {
    orders_[id] = {side, price, quantity};
    if (side == 0) {
        if(bid_quant[price]==0) bids_.push(price);
        bid_quant[price] += quantity;
        
    } else {
        if(ask_quant[price]==0) asks_.push(price);
        ask_quant[price] += quantity;
    }

}

void OrderBook::cancel_order(uint64_t id) {
    auto it = orders_.find(id);
    if (it == orders_.end()) return;

    auto& order = it->second;
    if (order.side == 0) {
        bid_quant[order.price] -= order.quantity;
        while(!bids_.empty() && bid_quant[bids_.top()]<=0) {
            bids_.pop();
        }
        // auto bit = bids_.find(order.price);
        // if (bit != bids_.end()) {
        //     bit->second -= order.quantity;
        //     if (bit->second <= 0) bids_.erase(bit);
        // }
    } else {
        ask_quant[order.price] -=order.quantity;
        while(!asks_.empty()&&ask_quant[asks_.top()]<=0){
            asks_.pop();
        }
        // auto ait = asks_.find(order.price);
        // if (ait != asks_.end()) {
        //     ait->second -= order.quantity;
        //     if (ait->second <= 0) asks_.erase(ait);
        // }
    }
    orders_.erase(it);
}

int64_t OrderBook::best_bid() const {
    return bids_.empty()?0:bids_.top();
}

int64_t OrderBook::best_ask() const {
    return asks_.empty() ? 0 : asks_.top();
}

} // namespace hftu