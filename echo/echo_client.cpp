#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    sockaddr_in serverAddr{};
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Ошибка создания сокета");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(7); // порт echo
    if (inet_pton(AF_INET, "172.16.40.13", &serverAddr.sin_addr) <= 0) {
        std::cerr << "Ошибка IP-адреса\n";
        close(sock);
        return 1;
    }

    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Ошибка подключения");
        close(sock);
        return 1;
    }

    std::cout << "Введите сообщение: ";
    std::string message;
    std::getline(std::cin, message);

    send(sock, message.c_str(), message.size(), 0);
    int len = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (len > 0) {
        buffer[len] = '\0';
        std::cout << "Ответ сервера: " << buffer << std::endl;
    } else {
        perror("Ошибка получения данных");
    }

    close(sock);
    return 0;
}
