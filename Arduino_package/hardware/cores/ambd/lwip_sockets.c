/* Build the bundled socket source in the Arduino core so it takes precedence
 * over sockets.o in the prebuilt SDK archive. Keep the UDP length helper in
 * this object so omitting it is a link error. When updating the archive,
 * check any new socket symbols to avoid extracting both objects. */
#include "ard_socket.h"
#include "../../system/component/common/network/lwip/lwip_v2.0.2/src/api/sockets.c"

int get_udp_packet_size(int sock, uint32_t *peer_addr, uint16_t *peer_port)
{
    struct sockaddr_storage from;
    socklen_t fromlen = sizeof(from);
    uint8_t unused;
    int length = lwip_recvfrom(sock, &unused, 0, MSG_DONTWAIT | MSG_PEEK | MSG_TRUNC,
                               (struct sockaddr *)&from, &fromlen);

    if (length == 0) {
        /* The Arduino UDP API uses zero for no pending packet. Consume an
         * empty datagram so it cannot hide subsequent packets from the caller. */
        lwip_recvfrom(sock, &unused, 0, MSG_DONTWAIT, NULL, NULL);
    } else if (length > 0 && from.ss_family == AF_INET) {
        const struct sockaddr_in *ipv4 = (const struct sockaddr_in *)&from;
        *peer_addr = ipv4->sin_addr.s_addr;
        *peer_port = lwip_ntohs(ipv4->sin_port);
    } else if (length > 0 && from.ss_family == AF_INET6) {
        const struct sockaddr_in6 *ipv6 = (const struct sockaddr_in6 *)&from;
        *peer_addr = 0;
        *peer_port = lwip_ntohs(ipv6->sin6_port);
    }

    return length > 0 ? length : 0;
}
