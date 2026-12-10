#pragma once

#include "rpcServer.h"
#include "net/globals.h"

#include <boost/asio/deadline_timer.hpp>

#include <memory>

class RPCConnection final
{
    public:
        RPCConnection(tcp::socket* socket);

    private:
        void handle_read(const boost::system::error_code& ec, size_t bytes);
        void handle_write(const boost::system::error_code&, size_t);
        void handle_timeout(const boost::system::error_code& ec);
        void finish();

        tcp::socket* m_socket;
        boost::asio::streambuf m_buffer;
        boost::asio::deadline_timer m_timer;

        // The timeout handler can still be queued after finish() deletes this
        // object. It checks this flag before touching any member.
        std::shared_ptr<bool> m_alive;
};
