#if !defined(PROTOCOL_HANDLER_H_)
#define PROTOCOL_HANDLER_H_

#include <unordered_map>
#include <string>
#include <cstdint>

#if defined(_WIN32)

#include <windows.h>

#else
#error "the serial communication uses the Win32 API, so this project only builds on Windows"
#endif

extern std::unordered_map<int, std::string> answers_name; // used for handling the answers of the cube

#define SNC 0xD3
#define ATX 0xD8
#define CLR 0xC3
#define CID 0x80 // possible commands

#define ACK 0x41
#define NAK 0x4E
#define MND 0x4D
#define NID 0x49
#define TOUT 0x44 // answers of the cube

class Protocol_handler{

public:
    Protocol_handler(const std::string &port_name = "COM8");
    virtual ~Protocol_handler();

    int open();
    int send_cube(char cid, uint8_t (*ptr)[8][8][8]);
    void activate_cube(char cid);
    void clear_cube();

private:
    int read_answer(); // waits for the 1 byte answer of the cube. returns -1 if there is no answer

    std::string port;
    char in[2];
    char out[2];
    int baudrate;
    HANDLE pcom;
    unsigned long n;
};

#endif