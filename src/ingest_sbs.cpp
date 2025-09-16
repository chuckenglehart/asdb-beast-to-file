#include <sstream>
#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include "sbs_message.hpp"

using namespace sbs;


enum class InputType {
    SBS,
    BEAST,
    UNKNOWN
};

int main(int argc, char *argv[])
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    int bytesRead = 0;
    char buffer[1024];
    int start_offset;
    unsigned long mlat_timestamp;
    InputType input = InputType::BEAST; // Default to BEAST input
    sbs::SbsMessage mess = sbs::SbsMessage("", SbsType::INFO);
    std::string line;
    sockaddr_in serverAddress;

    for(int i = 0; i < argc; i++){
        std::cout << "Argument "<< i << " = " << argv[i] << std::endl;
    }



    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(30005); // Connect to beast socket

    if (clientSocket < 0 ) {
        std::cerr << "Socket creation error" << std::endl;
        return -1;
    }

      // Convert IPv4 and IPv6 addresses from text to binary
    if (inet_pton(AF_INET, "192.168.10.208", &serverAddress.sin_addr) <= 0) {
        std::cerr << "Invalid address/ Address not supported" << std::endl;
        return -1;
    }

    // sending connection request
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    // sending data
    while(clientSocket) {
        memset(buffer, 0, sizeof(buffer)); // Null-terminate the received data

        bytesRead = read(clientSocket, buffer, sizeof(buffer) - 1);
        if (bytesRead <= 0) {   
            std::cerr << "Read error" << std::endl;
            return -1;
        }
        std::cout << "Received " << bytesRead << " bytes" << std::endl;
        if (input == InputType::BEAST) {
            start_offset = 0;
            while ((start_offset) < bytesRead) {
                if (buffer[start_offset] == 0x1A) { // ESC in beginning of beast message
                    if (buffer[start_offset +1] == 0x31) {
                        // mode AC frame
                        // 6 byte header
                        mlat_timestamp = (unsigned long)buffer[start_offset + 2] << 40 | (unsigned long)buffer[start_offset + 3] << 32 | (unsigned long)buffer[start_offset + 4] << 24 | (unsigned long)buffer[start_offset + 5] << 16 | (unsigned long)buffer[start_offset + 6] << 8 | (unsigned long)buffer[start_offset + 7];
                        // 1 byte rssi
                        // 2 byte mode AC data
                        std::cout << "Mode AC frame " << mlat_timestamp << std::endl;
                        start_offset += 11;
                    }
                    else if (buffer[start_offset +1] == 0x32) {
                        // mode S short frame
                        mlat_timestamp = (unsigned long)buffer[start_offset + 2] << 40 | (unsigned long)buffer[start_offset + 3] << 32 | (unsigned long)buffer[start_offset + 4] << 24 | (unsigned long)buffer[start_offset + 5] << 16| (unsigned long)buffer[start_offset + 6] << 8 | (unsigned long)buffer[start_offset + 7];
                        
                        // 6 byte header 
                        // 1 byte rssi
                        // 7 byte mode S short data
                        std::cout << "Mode S short frame " << mlat_timestamp << std::endl;
                        start_offset += 16;
                    
                    }
                    else if (buffer[start_offset +1] == 0x33) {
                        // mode S long frame
                        mlat_timestamp = (unsigned long)buffer[start_offset + 2] << 40 | (unsigned long)buffer[start_offset + 3] << 32 | (unsigned long)buffer[start_offset + 4] << 24 | (unsigned long)buffer[start_offset + 5] << 16| (unsigned long)buffer[start_offset + 6] << 8 | (unsigned long)buffer[start_offset + 7];
                        
                        // 6 byte header 
                        // 1 byte rssi
                        //14 byte mode S long data
                        std::cout << "Mode S long frame " << mlat_timestamp << std::endl;
                        start_offset += 23; // standard size fo mode S long frame
                            
                    }
                    else {
                        start_offset++;
                    }
                }
                else 
                    start_offset++;
            }
        }
        else if (input == InputType::SBS) {
            std::istringstream f(buffer);
            std::string line;    
            while (std::getline(f, line)) {
                //std::cout << line << std::endl;
                mess = sbs::SbsMessage(line, SbsType::INFO);
                if(mess.getIsOnGround())
                    std::cout << mess.getMessageICAO() << " on ground? " << mess.getIsOnGround() << std::endl;  
            }   
        }
        else {
            //std::cerr << "Unknown input type" << std::endl;
            return -1;
        }
    }
    // closing socket
    close(clientSocket);

    return 0;
}