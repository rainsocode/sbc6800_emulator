// ROM

#pragma once;
#include "pch.h"
#include "sbc6800.h"


CROM::CROM()
{
    cell = new BYTE[ROMSIZE];
}


CROM::~CROM()
{
    delete cell;
}


BOOL CROM::Read(WORD address, BYTE* p_datum)
{
    if (address < ROMSIZE)
    {
        *p_datum = cell[address];
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


BOOL CROM::Program(WORD address, BYTE datum)
{
    if (address < ROMSIZE)
    {
        cell[address] = datum;
        return TRUE;
    }
    else {
        return FALSE;
    }
}
