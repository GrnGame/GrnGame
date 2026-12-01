#pragma once
#include "grngame/math/types.h"

#ifndef ARRAY_LEN
#define ARRAY_LEN(a) ((int32)(sizeof(a) / sizeof((a)[0])))
#endif