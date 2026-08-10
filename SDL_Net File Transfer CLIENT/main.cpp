/*

    This file is the CLIENT program entry point -
    Typical program include hierarchy is currently as follows:
    [do this later]

    Acknowledgements:
    Lazy Foo Productions - OpenGL, Loading a Texture - https://lazyfoo.net/tutorials/OpenGL/06_loading_a_texture/index.php
    Sam Lantinga - SDL_net example chat client - https://github.com/SDL-mirror/SDL_net/blob/master/chat.cpp
    Graham Trott - Dynamic arrays in C++ - https://dev.to/gtanyware/dynamic-arrays-in-c-24oj

*/

/*
    Credit to https://dev.to/gtanyware/dynamic-arrays-in-c-24oj Graham Trott
    This is a doubly linked list element able to store any kind of data.
    The content is immutable within this class.
*/

#include <stdio.h>
#include <stdlib.h>
#include <iostream>

#include <SDL.h>
#include <SDL_events.h>
#include <SDL_thread.h>
#include <SDL_net.h>
#include "Network.h"

int findindex = 6;

#define movedistance 0.5
using namespace std;
#define game_state_off 42

int main( int argc, char* args[] )
{

    // ____ Beginning of network initialization block
    /* Initialize the network */
    if ( SDLNet_Init() < 0 ) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Couldn't initialize net: %s\n",
                     SDLNet_GetError());
        SDL_Quit();
        exit(1);
    }

    /* Allocate a vector of packets for client messages */
    packets = SDLNet_AllocPacketV(4, CHAT_PACKETSIZE);
    if ( packets == NULL ) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Couldn't allocate packets: Out of memory\n");
    }

    cout << "Enter the IP address to connect to:" << endl;
    cin >> ip_address_input;

    cout << "Enter a forwarded port to use:" << endl;
    cin >> port_input;

    int myInt(std::stoi(port_input));
    uint16_t myInt16(0);

    if (myInt <= static_cast<int>(UINT16_MAX) && myInt >=0) {
    myInt16 = static_cast<uint16_t>(myInt);
    }
    else {
        std::cout << "Couldn't convert string properly\n";
    }

    printf("Connecting to %s ... ", server);
    SDLNet_ResolveHost(&serverIP, server, myInt16);

    server = ip_address_input.c_str();

    printf("Connecting to %s ... ", "147.147.126.121");
    SDLNet_ResolveHost(&serverIP, server, 1338);
    if ( serverIP.host == INADDR_NONE ) {
        printf("Couldn't resolve hostname\n");
    } else {
        /* If we fail, it's okay, the GUI shows the problem */
        tcpsock = SDLNet_TCP_Open(&serverIP);
        if ( tcpsock == NULL ) {
            printf("Connect failed\n");
            return 0;
        } else {
            printf("Connected\n");
        }
    }
    /* Try ports in the range {CHAT_PORT - CHAT_PORT+10} */
    for ( int i=0; (udpsock == NULL) && i<1338; ++i ) {
        udpsock = SDLNet_UDP_Open(1338+i);
    }
    if ( udpsock == NULL ) {
        SDLNet_TCP_Close(tcpsock);
        tcpsock = NULL;
        printf("Couldn't create UDP endpoint\n");
    }

    /* Allocate the socket set for polling the network */
    socketset = SDLNet_AllocSocketSet(2);
    if ( socketset == NULL ) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Couldn't create socket set: %s\n",
                     SDLNet_GetError());
    }
    SDLNet_TCP_AddSocket(socketset, tcpsock);
    SDLNet_UDP_AddSocket(socketset, udpsock);

    cout << "What is your identity:" << endl;
    cin >> client_identity;
    name = client_identity.c_str();

    string inputstream;

    //_______________//

    cin >> inputstream;

	SDL_Quit();
	return 0;
}
