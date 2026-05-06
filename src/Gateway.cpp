#include "Gateway.hpp"
#include <iostream>

namespace lumina::net {

Gateway::Gateway(asio::io_context& io_context, short port, MatchingEngine& engine)
    : acceptor_(io_context, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port)), engine_(engine) {
    start_accept();
}

void Gateway::start_accept() {
    do_accept();
}

void Gateway::do_accept() {
    acceptor_.async_accept([this](std::error_code ec, asio::ip::tcp::socket socket) {
        if (!ec) {
            std::make_shared<Session>(std::move(socket), engine_)->start();
        }
        do_accept();
    });
}

void Session::start() {
    do_read();
}

void Session::do_read() {
    auto self(shared_from_this());
    socket_.async_read_some(asio::buffer(&current_order_, sizeof(Order)),
        [this, self](std::error_code ec, std::size_t length) {
            if (!ec && length == sizeof(Order)) {
                engine_.submit_order(current_order_);
                do_read();
            }
        });
}

} // namespace lumina::net
