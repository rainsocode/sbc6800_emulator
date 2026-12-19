// RAM

#pragma once;
#include "pch.h"
#include "sbc6800.h"


CRAM::CRAM()
{
    cell = new BYTE[RAMSIZE];
}


CRAM::~CRAM()
{
    delete cell;
}


BOOL CRAM::Read(WORD address, BYTE* p_datum)
{
    if (address < RAMSIZE)
    {
        *p_datum = cell[address];
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


BOOL CRAM::Write(WORD address, BYTE datum)
{
    if (address < RAMSIZE)
    {
        cell[address] = datum;
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}
