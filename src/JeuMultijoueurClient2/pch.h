#pragma once

#ifdef _DEBUG
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <crtdbg.h>
#include <cstdlib>
#include <cmath>
#include <unordered_map>
#include <iostream>
#include <random>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <Windows.h>
#include <list>
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "Ws2_32.lib")


#define DEBUG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DEBUG_NEW
#endif