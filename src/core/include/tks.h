#ifndef TKS_CORE_TKS_H
#define TKS_CORE_TKS_H

#include "../../config.h"
#include "../include/tk.h"

#include <hm_arr.h>

struct tk* tks_get(hm_arr* tks, int No);
enum ret tks_del(hm_arr* tks, int No);
struct tk* tks_pop(hm_arr* tks, int No);

#endif