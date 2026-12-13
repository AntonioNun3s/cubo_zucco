#include "protocol_handler.h"
#include <iostream>
#include <cstring>

std::unordered_map<int, std::string> answers_name = { // used for handling the answers of the cube
    {0x41, "ACK"},
    {0x4E, "NAK"},
    {0x4D, "MND"},
    {0x49, "NID"},
    {0x44, "TOUT"}};

// gets the name of an answer to print it on the errors

static std::string answer_name(int answer){
    if(answer < 0) return "sem resposta";

    auto it = answers_name.find(answer);
    if(it == answers_name.end()) return "desconhecido";

    return it->second;
}

Protocol_handler::Protocol_handler(const std::string &port_name){
    baudrate = 115200;
    port = port_name;
}

Protocol_handler::~Protocol_handler(){

}

// creates a serial communcation with the cube (windows only)

int Protocol_handler::open(){
    DCB cdcb;
    COMMTIMEOUTS comto;
    std::string device = "\\\\.\\" + port; // the \\.\ prefix is needed for COM10 and above

    pcom = CreateFileA(
        device.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (pcom == INVALID_HANDLE_VALUE) {
        std::cerr << "Nao abriu a " << port << std::endl;
        return 1;
    }

    GetCommState(pcom, &cdcb);

    cdcb.BaudRate = baudrate;
    cdcb.ByteSize = 8;
    cdcb.StopBits = ONESTOPBIT;
    cdcb.Parity = EVENPARITY;

    if (!SetCommState(pcom, &cdcb)) {
        std::cerr << "SetCommState" << std::endl;
        return 2;
    }

    GetCommTimeouts(pcom, &comto);
    comto.ReadIntervalTimeout = MAXDWORD;
    comto.ReadTotalTimeoutMultiplier = 0;
    comto.ReadTotalTimeoutConstant = 0;
    comto.WriteTotalTimeoutMultiplier = 0;
    comto.WriteTotalTimeoutConstant = 0;
    SetCommTimeouts(pcom, &comto);
    return 0;
}

// the port returns right away even when nothing has arrived yet (see the timeouts above),
// so it keeps reading until the cube answers or the tries run out

int Protocol_handler::read_answer(){

    int tries = 10000;

    do{
        ReadFile(pcom, out, 1, &n, NULL);
        tries--;

    }while(n == 0 && tries > 0);

    if(n == 0) return -1;

    return (unsigned char)out[0];
}

int Protocol_handler::send_cube(char cid, uint8_t (*cube_leds)[8][8][8]){

    in[0] = SNC;
    in[1] = cid + CID;

    WriteFile(pcom, in, 2, &n, NULL);

    int answer = read_answer();

    if(answer != MND && answer != ACK){

        std::cerr << "resposta invalida. codigo de erro: " << answer_name(answer) << std::endl;
        return 1;
    }

    std::cout << "autorizado!. codigo de envio: " << answer_name(answer) << std::endl;

    WriteFile(pcom, cube_leds, 512, &n, NULL);

    answer = read_answer();

    if(answer != ACK){
        std::cerr << "nao foi possivel enviar a imagem. codigo de erro: " << answer_name(answer) << std::endl;
        return 2;
    }

    std::cout << "imagem " << (int)cid << " enviada" << std::endl;

    return 0;

}

void Protocol_handler::activate_cube(char cid){

    in[0] = ATX;
    in[1] = cid + CID;
    
    WriteFile(pcom, in, 2, &n, NULL);

    read_answer(); // reads the answer so it doesn't get mixed with the next command
}

void Protocol_handler::clear_cube(){

    in[0] = CLR;
    in[1] = CLR;

    WriteFile(pcom, in, 2, &n, NULL);

    read_answer(); // reads the answer so it doesn't get mixed with the next command
}

