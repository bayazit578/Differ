#pragma once

#include "include.h"

enum Oper {
        not_found = -1,
        add_func  =  0,
        sub_func  =  1,
        mul_func  =  2,
        div_func  =  3,
        pow_func  =  4,
        cos_func  =  5,
        sin_func  =  6,
        tg_func   =  7,
        ctg_func  =  8,
        sh_func   =  9,
        ch_func   =  10,
        th_func   =  11,
        cth_func  =  12,
        acos_func =  13,
        asin_func =  14,
        atg_func  =  15,
        actg_func =  16,
        ash_func  =  17,
        ach_func  =  18,
        ath_func  =  19,
        acth_func =  20,
        ln_func   =  21,
        exp_func  =  22,
        der_func  =  23,
        };

enum Typesymb {
        oper = 0,
        num  = 1,
        var  = 2,
        };

typedef union {
        double num;
        Oper   oper_t;
        char*  str;
        } Val;

typedef struct {
        Typesymb type;
        Val      value;
        } Tagged_val;

typedef struct {
        Oper        type;
        const char* name;
        uint32_t    name_len;
        int         arg_c;
        } Operators;
