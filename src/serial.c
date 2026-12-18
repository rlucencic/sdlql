/*
 * The QL's serial ports on the network: SER1 on TCP port 2301, SER2 on 2302
 * (`nc <the Pi> 2301`; every interface, as the web page). One client a port, the newest connection
 * replacing the one before. What the QL sends goes to the client, what the
 * client sends the QL receives (QDOS: OPEN #3,ser1 / LOAD ser1z / COPY
 * ser1z TO ...); with no client the QL's output is lost, as on a port with
 * nothing plugged in. Bytes are passed as they are (no telnet negotiation:
 * use nc, or telnet in raw mode).
 */
#include <string.h>
#include "emu/log.h"
#include "emu/net.h"
#include "emu/thread.h"
#include "ql.h"
#include "serial.h"

#define PORT_BASE       2301
#define BUF             512

static const char *TAG = "serial";

static emu_socket_t s_listen[QL_SER_PORTS] = { EMU_NO_SOCKET, EMU_NO_SOCKET };
static emu_socket_t s_client[QL_SER_PORTS] = { EMU_NO_SOCKET, EMU_NO_SOCKET };
static volatile bool s_connected[QL_SER_PORTS];

/* Bytes read from a client the QL hasn't taken yet, and bytes from the QL
 * the client hasn't taken yet
 */
static struct {
    uint8_t data[BUF];
    int pos, len;
} s_in[QL_SER_PORTS], s_out[QL_SER_PORTS];

static void drop(int p)
{
    if (s_client[p] != EMU_NO_SOCKET) {
        emu_net_close(s_client[p]);
        s_client[p] = EMU_NO_SOCKET;
    }
    s_connected[p] = false;
    ql_ser_connect(p, false);
    s_in[p].pos = s_in[p].len = 0;
    s_out[p].pos = s_out[p].len = 0;
}

static emu_socket_t listener(int port)
{
    emu_socket_t fd = emu_net_listen(true, port, 1);
    if (fd != EMU_NO_SOCKET) {
        emu_net_nonblocking(fd);
    }
    return fd;
}

static int serial_thread(void *arg)
{
    for (int p = 0; p < QL_SER_PORTS; p++) {
        s_listen[p] = listener(PORT_BASE + p);
        if (s_listen[p] == EMU_NO_SOCKET) {
            EMU_LOGW(TAG, "SER%d: no TCP port %d", p + 1, PORT_BASE + p);
        }
    }
    for (;;) {
        /* the listeners, and each client once the QL took its last bytes */
        emu_socket_t socks[2 * QL_SER_PORTS];
        bool rd[2 * QL_SER_PORTS];
        for (int p = 0; p < QL_SER_PORTS; p++) {
            socks[2 * p] = s_listen[p];
            socks[2 * p + 1] = s_client[p] != EMU_NO_SOCKET && s_in[p].pos >= s_in[p].len ? s_client[p] : EMU_NO_SOCKET;
        }
        emu_net_poll(socks, rd, 2 * QL_SER_PORTS, 20);

        for (int p = 0; p < QL_SER_PORTS; p++) {
            if (rd[2 * p]) {
                emu_socket_t fd = emu_net_accept(s_listen[p]);
                if (fd != EMU_NO_SOCKET) {
                    drop(p);                    /* the newest connection wins */
                    emu_net_nodelay(fd);
                    emu_net_nonblocking(fd);
                    s_client[p] = fd;
                    s_connected[p] = true;
                    ql_ser_connect(p, true);
                    EMU_LOGI(TAG, "SER%d: a client on TCP port %d", p + 1, PORT_BASE + p);
                }
            }
            if (s_client[p] == EMU_NO_SOCKET) {
                continue;
            }
            /* client to the QL */
            if (rd[2 * p + 1]) {
                int n = emu_net_recv(s_client[p], s_in[p].data, BUF);
                if (n == 0 || n == -1) {
                    EMU_LOGI(TAG, "SER%d: the client left", p + 1);
                    drop(p);
                    continue;
                }
                if (n > 0) {
                    s_in[p].pos = 0;
                    s_in[p].len = n;
                }
            }
            if (s_in[p].pos < s_in[p].len) {
                s_in[p].pos += ql_ser_give(p, s_in[p].data + s_in[p].pos, s_in[p].len - s_in[p].pos);
            }
            /* the QL to the client */
            if (s_out[p].pos >= s_out[p].len) {
                s_out[p].pos = 0;
                s_out[p].len = ql_ser_take(p, s_out[p].data, BUF);
            }
            if (s_out[p].pos < s_out[p].len) {
                int n = emu_net_send(s_client[p], s_out[p].data + s_out[p].pos, (size_t)(s_out[p].len - s_out[p].pos));
                if (n > 0) {
                    s_out[p].pos += n;
                } else if (n == -1) {
                    drop(p);
                }
            }
        }
    }
    return 0;
}

/* A thread of its own, started once the machine runs (the boards wait for
 * their speaker's buffers; here it's only the same order)
 */
void serial_start(void)
{
    static bool started;
    if (!started) {
        started = true;
        if (!emu_thread_start("serial", serial_thread, NULL)) {
            EMU_LOGW(TAG, "no serial thread");
        }
    }
}

bool serial_connected(int port)
{
    return port >= 0 && port < QL_SER_PORTS && s_connected[port];
}

int serial_tcp_port(int port)
{
    return PORT_BASE + port;
}
