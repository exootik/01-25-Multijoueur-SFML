#pragma once

#ifdef _DEBUG
#include <winsock2.h>
#include <ws2tcpip.h>
#include <crtdbg.h>
#include <cmath>
#include <iostream>
#include <random>
#include <Windows.h>
#include <list>
#include <vector>
#include <string>
#include <unordered_map>
#pragma comment(lib, "Ws2_32.lib")

#define DEBUG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DEBUG_NEW
#endif