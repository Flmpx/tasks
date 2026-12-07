#ifndef TKS_CORE_FILE_H
#define TKS_CORE_FILE_H

#include "../../config.h"

#include <hm_arr.h>

enum ret load(hm_arr* tks, const char* filename);

enum ret save(hm_arr* tks, const char* filename);

#endif