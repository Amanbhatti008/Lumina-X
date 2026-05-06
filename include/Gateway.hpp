#pragma once
#include <asio.hpp>
#include "MatchingEngine.hpp"
#include <memory>
#include <utility>

namespace lumina::net {

class Gateway {
public:
    Gateway(asio::io_context& io_context, short port, MatchingEngine& engine);
    void start_accept();

private:
    asio::ip::tcp::acceptor acceptor_;
    MatchingEngine& engine_;

    void do_accept();
};

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(asio::ip::tcp::socket socket, MatchingEngine& engine)
        : socket_(std::move(socket)), engine_(engine) {}

    void start();

private:
    void do_read();
    asio::ip::tcp::socket socket_;
    MatchingEngine& engine_;
    Order current_order_;
};

} // namespace lumina::net

