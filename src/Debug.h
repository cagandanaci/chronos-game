#pragma once

#define DEBUG_LOG_ONCE(text)\
do{\
	static bool printed = false;\
	if(!printed)\
		std::cerr << text << std::endl;\
	printed = true;\
}while(0)