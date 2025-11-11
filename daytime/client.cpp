#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    sockaddr_in serverAddr{};
    char buffer[1024];
    socklen_t addrLen = sizeof(serverAddr);

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Ошибка создания сокета");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(13); // порт службы daytime
    if (inet_pton(AF_INET, "172.16.40.1", &serverAddr.sin_addr) <= 0) {
        std::cerr << "Ошибка IP-адреса\n";
        close(sock);
        return 1;
    }

    // Отправляем пустое сообщение для запроса времени
    sendto(sock, "", 1, 0, (sockaddr*)&serverAddr, addrLen);

    int len = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, (sockaddr*)&serverAddr, &addrLen);
    if (len < 0) {
        perror("Ошибка получения данных");
        close(sock);
        return 1;
    }

    buffer[len] = '\0';
    std::cout << "Ответ сервера: " << buffer << std::endl;

    close(sock);
    return 0;
}
