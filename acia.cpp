// ACIA - Asynchronous Communications Interface Adapter MC6850

#pragma once;
#include "pch.h"
#include "sbc6800.h"

void CACIA::Reset()
{
    status.status.recieveDataRegisterFull = 0;
    status.status.transmitDataRegisterEmpty = 1;
    status.status.interruptRequest = 1;
}


BOOL CACIA::Transmit()
{
    if (status.status.transmitDataRegisterEmpty == 1)
    {
        return FALSE;
    }

    if (p_sbc6800->p_sio->Transmit(transmit))
    {
        status.status.transmitDataRegisterEmpty = 1;
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

BOOL CACIA::Recieve(BYTE datum)
{
    recieve = datum;
    status.status.recieveDataRegisterFull = 1;
    if (control.control.recieveInterrupt)
    {
        status.status.interruptRequest = 0;
        p_sbc6800->p_mpu->Interrupt();
        status.status.interruptRequest = 1;
    }
    // transmit = recieve;  Transmit();  // 繧ｨ繧ｳ繝ｼ繝舌ャ繧ｯ
    return TRUE;
}

BOOL CACIA::Read(WORD address, BYTE* p_datum)
{
    if (address & 0x0001)
    {
        // recieve register
        *p_datum = recieve;
        status.status.recieveDataRegisterFull = 0;
        return TRUE;
    }
    else
    {
        // status register
        *p_datum = status.byte;
        return TRUE;
    }
}

BOOL CACIA::Write(WORD address, BYTE datum)
{
    if (address & 0x0001)
    {
        // transmit register
        transmit = datum;
        status.status.transmitDataRegisterEmpty = 0;
        return TRUE;
    }
    else
    {
        // control register
        control.byte = datum;
        return TRUE;
    }
}
