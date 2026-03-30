#include <stdio.h>
#include <sys/socket.h>
#include <linux/if_packet.h>
#include <net/ethernet.h>
#include <unistd.h>

#define MAX_ETH_FRAME_LEN 65536

int main() {
	unsigned char	buffer[MAX_ETH_FRAME_LEN];
	int				socket_fd;
	int				len;

	int socket_fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	//                    ↑          ↑           ↑
	//            work at        give me      capture
	//            ethernet       raw bytes    everything
	//            level          unprocessed  (converted to
	//                                        network byte order)
	if (socket_fd == -1) {
		perror("socket");
		return 1;
	}

	while (1) {
		len = recvfrom(socket_fd, buffer, MAX_ETH_FRAME_LEN, 0, NULL, NULL);
		if (len == -1) {
			perror("recvfrom");
			close(socket_fd);
			return 1;
		}

		printf("Received an Ethernet frame of length %d bytes\n", len);
	}

	close(socket_fd);
	return 0;
}