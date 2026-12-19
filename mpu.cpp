// MPU - MC6800

#pragma once;
#include "pch.h"
#include "sbc6800.h"


// for trace
CString message = CString(_T(""));
CString item;

#define TRACENEW\
    if (p_sbc6800->trace > 0)\
    {\
        message = CString(_T(""));\
    }

#define TRACEAPPEND(...)\
    if (p_sbc6800->trace > 0)\
    {\
        item.Format(__VA_ARGS__);\
        message += item;\
    }

#define TRACEWRITE\
    if (p_sbc6800->trace > 0)\
    {\
        item.Format(_T("\r"));\
        message += item;\
        p_sbc6800->TraceWrite(message);\
    }


// addressings
// datum would be in d.byte, address would be in w.wbyte
#define INDEXED\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(d.byte));\
        w.wbyte = x.wbyte + d.byte;\
        TRACEAPPEND(_T(" %02X,X X:%04X %02X+X:%04X")\
            , d.byte, x.wbyte, d.byte, w.wbyte)\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" D:%02X"), d.byte)\
    } while (0);

#define EXTENDED\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(w.byte.h));\
        p_sbc6800->Read(pc.wbyte++, &(w.byte.l));\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" %04X D:%02X"), w.wbyte, d.byte);\
    } while (0);

#define IMMEDIATEA\
    do {\
       p_sbc6800->Read(pc.wbyte++, &(d.byte));\
       TRACEAPPEND(_T(" #%02X A:%02X"), d.byte, a.byte);\
    } while (0);

#define IMMEDIATEB\
    do {\
       p_sbc6800->Read(pc.wbyte++, &(d.byte));\
       TRACEAPPEND(_T(" #%02X B:%02X"), d.byte, b.byte);\
    } while (0);

#define DIRECTA\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(d.byte));\
        TRACEAPPEND(_T(" %02X"), d.byte);\
        w.wbyte = d.byte;\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" A:%02X D:%02X"), a.byte, d.byte);\
    } while (0);

#define DIRECTB\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(d.byte));\
        TRACEAPPEND(_T(" %02X"), d.byte);\
        w.wbyte = d.byte;\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" B:%02X D:%02X"), b.byte, d.byte);\
    } while (0);

#define INDEXEDA\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(d.byte));\
        w.wbyte = x.wbyte + d.byte;\
        TRACEAPPEND(_T(" %02X,X X:%04X %02X+X:%04X A:%02X")\
            , d.byte, x.wbyte, d.byte, w.wbyte, a.byte)\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" D:%02X"), d.byte)\
    } while (0);

#define INDEXEDB\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(d.byte));\
        w.wbyte = x.wbyte + d.byte;\
        TRACEAPPEND(_T(" %02X,X X:%04X %02X+X:%04X B:%02X")\
            , d.byte, x.wbyte, d.byte, w.wbyte, b.byte)\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" D:%02X"), d.byte)\
    } while (0);

#define EXTENDEDA\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(w.byte.h));\
        p_sbc6800->Read(pc.wbyte++, &(w.byte.l));\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" %04X A:%02X D:%02X"), w.wbyte, a.byte, d.byte);\
    } while (0);

#define EXTENDEDB\
    do {\
        p_sbc6800->Read(pc.wbyte++, &(w.byte.h));\
        p_sbc6800->Read(pc.wbyte++, &(w.byte.l));\
        p_sbc6800->Read(w.wbyte, &(d.byte));\
        TRACEAPPEND(_T(" %04X B:%02X D:%02X"), w.wbyte, b.byte, d.byte);\
    } while (0);


// instructions
// calcuration of mono operands, a/b/d
#define BRANCH\
    do {\
        if (d.bit.b7)  pc.byte.h--;\
        pc.wbyte += d.byte;\
    } while (0);

#define NEG(_x_)\
    do {\
        _x_.byte = -_x_.byte;\
        cc.flag.c = (_x_.byte != 0);\
        cc.flag.v = (_x_.byte == 0x80);\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
    } while (0);

#define COM(_x_)\
    do {\
        _x_.byte = ~_x_.byte;\
        cc.flag.c = 1;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define LSR(_x_)\
    do {\
        cc.flag.c = _x_.bit.b0;\
        _x_.byte = _x_.byte >> 1;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = 0;\
        cc.flag.v = (cc.flag.n != cc.flag.c);\
    } while (0);

#define ROR(_x_)\
    do {\
        TRACEAPPEND(_T(" C:%1u"), cc.flag.c)\
        s.byte = _x_.byte >> 1;\
        s.bit.b7 = cc.flag.c;\
        cc.flag.c = _x_.bit.b0;\
        _x_.byte = s.byte;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = (cc.flag.n != cc.flag.c);\
    } while (0);

#define ASR(_x_)\
    do {\
        cc.flag.c = _x_.bit.b0;\
        _x_.byte = _x_.byte >> 1;\
        _x_.bit.b7 = _x_.bit.b6;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = (cc.flag.n != cc.flag.c);\
    } while (0);

#define ASL(_x_)\
    do {\
        cc.flag.c = _x_.bit.b7;\
        _x_.byte = _x_.byte << 1;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = (cc.flag.n != cc.flag.c);\
    } while (0);

#define ROL(_x_)\
    do {\
        TRACEAPPEND(_T(" C:%1u"), cc.flag.c)\
        s.byte = _x_.byte << 1;\
        s.bit.b0 = cc.flag.c;\
        cc.flag.c = _x_.bit.b7;\
        _x_.byte = s.byte;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = (cc.flag.n != cc.flag.c);\
    } while (0);

#define DEC(_x_)\
    do {\
        cc.flag.v = (_x_.byte == 0x80);\
        _x_.byte--;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
    } while (0);

#define INC(_x_)\
    do {\
        cc.flag.v = (_x_.byte == 0x7F);\
        _x_.byte++;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
    } while (0);

#define TST(_x_)\
    do {\
        cc.flag.c = 0;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define CLR(_x_)\
    do {\
        _x_.byte = 0;\
        cc.flag.c = 0;\
        cc.flag.z = 1;\
        cc.flag.n = 0;\
        cc.flag.v = 0;\
    } while (0);

// calcuration between two operands, a/b and d
#define SUB(_x_)\
    do {\
        r.wbyte = _x_.byte;\
        r.bit.b8 = 1;\
        r.wbyte -= d.byte;\
        cc.flag.c = !r.bit.b8;\
        cc.flag.z = (r.byte.l == 0);\
        cc.flag.n = r.bit.b7;\
        cc.flag.v = (_x_.bit.b7 && !d.bit.b7 && !r.bit.b7)\
            || (!_x_.bit.b7 && d.bit.b7 && r.bit.b7);\
        _x_.byte = r.byte.l;\
    } while (0);

#define CMP(_x_)\
    do {\
        r.wbyte = _x_.byte;\
        r.bit.b8 = 1;\
        r.wbyte -= d.byte;\
        cc.flag.c = !r.bit.b8;\
        cc.flag.z = (r.byte.l == 0);\
        cc.flag.n = r.bit.b7;\
        cc.flag.v = (_x_.bit.b7 && !d.bit.b7 && !r.bit.b7)\
            || (!_x_.bit.b7 && d.bit.b7 && r.bit.b7);\
    } while (0);

#define SBC(_x_)\
    do {\
        TRACEAPPEND(_T(" C:%1u"), cc.flag.c)\
        r.wbyte = _x_.byte;\
        r.bit.b8 = 1;\
        r.wbyte -= d.byte;\
        r.wbyte -= cc.flag.c;\
        cc.flag.c = !r.bit.b8;\
        cc.flag.z = (r.byte.l == 0);\
        cc.flag.n = r.bit.b7;\
        cc.flag.v = (_x_.bit.b7 && !d.bit.b7 && !r.bit.b7)\
            || (!_x_.bit.b7 && d.bit.b7 && r.bit.b7);\
        _x_.byte = r.byte.l;\
    } while (0);

#define AND(_x_)\
    do {\
        _x_.byte &= d.byte;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define BIT(_x_)\
    do {\
        d.byte &= _x_.byte;\
        cc.flag.z = (d.byte == 0);\
        cc.flag.n = d.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define LDA(_x_)\
    do {\
        _x_.byte = d.byte;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define STA(_x_)\
    do {\
        p_sbc6800->Write(w.wbyte, _x_.byte);\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define EOR(_x_)\
    do {\
        _x_.byte ^= d.byte;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define ADC(_x_)\
    do {\
        TRACEAPPEND(_T(" C:%1u"), cc.flag.c)\
        r.wbyte = _x_.byte;\
        r.wbyte += d.byte;\
        r.wbyte += cc.flag.c;\
        cc.flag.c = r.bit.b8;\
        cc.flag.z = (r.byte.l == 0);\
        cc.flag.n = r.bit.b7;\
        cc.flag.v = (_x_.bit.b7 && d.bit.b7 && !r.bit.b7)\
            || (!_x_.bit.b7 && !d.bit.b7 && r.bit.b7);\
        cc.flag.h = (_x_.bit.b3 && d.bit.b3)\
            || (_x_.bit.b3 && !r.bit.b3)\
            || (d.bit.b3 && !r.bit.b3);\
        _x_.byte = r.byte.l;\
    } while (0);

#define ORA(_x_)\
    do {\
        _x_.byte |= d.byte;\
        cc.flag.z = (_x_.byte == 0);\
        cc.flag.n = _x_.bit.b7;\
        cc.flag.v = 0;\
    } while (0);

#define ADD(_x_)\
    do {\
        r.wbyte = _x_.byte;\
        r.wbyte += d.byte;\
        cc.flag.c = r.bit.b8;\
        cc.flag.z = (r.byte.l == 0);\
        cc.flag.n = r.bit.b7;\
        cc.flag.v = (_x_.bit.b7 && d.bit.b7 && !r.bit.b7)\
            || (!_x_.bit.b7 && !d.bit.b7 && r.bit.b7);\
        cc.flag.h = (_x_.bit.b3 && d.bit.b3)\
            || (_x_.bit.b3 && !r.bit.b3)\
            || (d.bit.b3 && !r.bit.b3);\
        _x_.byte = r.byte.l;\
    } while (0);


// functions
void CMPU::Reset()
{
    WAI = FALSE;
    cc.bit.b6 = 1;
    cc.bit.b7 = 1;
    cc.flag.i = 1;  // disable interrupt
    p_sbc6800->Read(0xFFFE, &(pc.byte.h));
    p_sbc6800->Read(0xFFFF, &(pc.byte.l));
}


void CMPU::Interrupt()
{
    if (!cc.flag.i) {
        if (!WAI) {
            p_sbc6800->Write(sp.wbyte--, pc.byte.l);
            p_sbc6800->Write(sp.wbyte--, pc.byte.h);
            p_sbc6800->Write(sp.wbyte--, x.byte.l);
            p_sbc6800->Write(sp.wbyte--, x.byte.h);
            p_sbc6800->Write(sp.wbyte--, a.byte);
            p_sbc6800->Write(sp.wbyte--, b.byte);
            p_sbc6800->Write(sp.wbyte--, cc.byte);
        }
        WAI = FALSE;
        cc.flag.i = 1;
        p_sbc6800->Read(0xFFF8, &(pc.byte.h));
        p_sbc6800->Read(0xFFF9, &(pc.byte.l));
    }
}


void CMPU::Proceed()
{
    BYTE opcode;
    SREGISTER d;  // datum of single byte
    WREGISTER w;  // datum or address of double bytes
    SREGISTER s;  // calcuration result or temporal value of single byte
    WREGISTER r;  // calcuration result of temporal value of double bytes

    if (WAI)
    {
        return;
    }
    TRACENEW
    TRACEAPPEND(_T("%04X"), pc.wbyte);
    p_sbc6800->Read(pc.wbyte++, &opcode);
    TRACEAPPEND(_T(" %02X"), opcode);
    switch (opcode)
    {
        case 0x00:  // Undocumented
        case 0x01:  // NOP    
        case 0x02:  // Undocumented
        case 0x03:  // Undocumented
        case 0x04:  // Undocumented
        case 0x05:  // Undocumented
            break;
        case 0x06:  // TAP
            TRACEAPPEND(_T(" TAP A:%02X"), a.byte);
            cc.byte = a.byte;
            cc.bit.b6 = 1;
            cc.bit.b7 = 1;
            TRACEAPPEND(_T(" -> H:%1u I:%1u N:%1u Z:%1u V:1u C:%1u")
                , cc.flag.h, cc.flag.i, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x07:  // TPA
            TRACEAPPEND(_T(" TPA H:%1u I:%1u N:%1u Z:%1u V:1u C:%1u")
                , cc.flag.h, cc.flag.i, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            a.byte = cc.byte;
            TRACEAPPEND(_T(" -> A:%02X"), a.byte);
            break;
        case 0x08:  // INX
            TRACEAPPEND(_T(" INX X:%04X"), x.wbyte);
            x.wbyte++;
            cc.flag.z = (x.wbyte == 0);
            TRACEAPPEND(_T(" -> X:%04X Z:%1u"), x.wbyte, cc.flag.z);
            break;
        case 0x09:  // DEX
            TRACEAPPEND(_T(" DEX X:%04X"), x.wbyte);
            x.wbyte--;
            cc.flag.z = (x.wbyte == 0);
            TRACEAPPEND(_T(" -> X:%04X Z:%1u"), x.wbyte, cc.flag.z);
            break;
        case 0x0A:  // CLV
            TRACEAPPEND(_T(" CLV"));
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> V:%1u"), cc.flag.v);
            break;
        case 0x0B:  // SEV
            TRACEAPPEND(_T(" SEV"));
            cc.flag.v = 1;
            TRACEAPPEND(_T(" -> V:%1u"), cc.flag.v);
            break;
        case 0x0C:  // CLC
            TRACEAPPEND(_T(" CLC"));
            cc.flag.c = 0;
            TRACEAPPEND(_T(" -> C:%1u"), cc.flag.c);
            break;
        case 0x0D:  // SEC
            TRACEAPPEND(_T(" SEC"));
            cc.flag.c = 1;
            TRACEAPPEND(_T(" -> C:%1u"), cc.flag.c);
            break;
        case 0x0E:  // CLI
            TRACEAPPEND(_T(" CLI"));
            cc.flag.i = 0;
            TRACEAPPEND(_T(" -> I:%1u"), cc.flag.i);
            break;
        case 0x0F:  // SEI
            TRACEAPPEND(_T(" SEI"));
            cc.flag.i = 1;
            TRACEAPPEND(_T(" -> I:%1u"), cc.flag.i);
            break;

        case 0x10:  // SBA
            TRACEAPPEND(_T(" SBA A:%02X B:%02X"), x.wbyte, a.byte, b.byte);
            d.byte = b.byte;
            SUB(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x11:  // CBA
            TRACEAPPEND(_T(" CBA A:%02X B:%02X"), a.byte, b.byte);
            d.byte = b.byte;
            CMP(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x12:  // Undocumented
        case 0x13:  // Undocumented
        case 0x14:  // Undocumented - NBA
            TRACEAPPEND(_T(" NBA A:%02X B:%02X"), a.byte, b.byte);
            d.byte = b.byte;
            AND(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x15:  // Undocumented - NOP
            break;
        case 0x16:  // TAB
            TRACEAPPEND(_T(" TAB A:%02X"), a.byte);
            d.byte = a.byte;
            LDA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x17:  // TBA
            TRACEAPPEND(_T(" TBA B:%02X"), b.byte);
            d.byte = b.byte;
            LDA(a)
            a = b;
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x18:  // Undocumented - DAA - To Deceive Universal Monitor
            // break;
        case 0x19:  // DAA
            TRACEAPPEND(_T(" DAA A:%02X H:%1u C:%1u"), a.byte, cc.flag.h, cc.flag.c);
            if (!cc.flag.c && ((a.byte & 0xf0) < 0xa0) && !cc.flag.h && ((a.byte & 0x0f) < 0x0a))
            {
                r.wbyte = a.byte;
                cc.flag.c = 0;
            }
            else if (!cc.flag.c && ((a.byte & 0xf0) < 0x90) && !cc.flag.h && ((a.byte & 0x0f) > 0x09))
            {
                r.wbyte = a.byte + 0x06;
                cc.flag.c = 0;
            }
            else if (!cc.flag.c && ((a.byte & 0xf0) < 0xa0) && cc.flag.h && ((a.byte & 0x0f) < 0x04))
            {
                r.wbyte = a.byte + 0x06;
                cc.flag.c = 0;
            }
            else if (!cc.flag.c && ((a.byte & 0xf0) > 0x90) && !cc.flag.h && ((a.byte & 0x0f) < 0x0a))
            {
                r.wbyte = a.byte + 0x60;
                cc.flag.c = 1;
            }
            else if (!cc.flag.c && ((a.byte & 0xf0) > 0x80) && !cc.flag.h && ((a.byte & 0x0f) > 0x09))
            {
                r.wbyte = a.byte + 0x66;
                cc.flag.c = 1;
            }
            else if (!cc.flag.c && ((a.byte & 0xf0) > 0x90) && cc.flag.h && ((a.byte & 0x0f) < 0x04))
            {
                r.wbyte = a.byte + 0x66;
                cc.flag.c = 1;
            }
            else if (cc.flag.c && ((a.byte & 0xf0) < 0x30) && !cc.flag.h && ((a.byte & 0x0f) < 0x0a))
            {
                r.wbyte = a.byte + 0x60;
                cc.flag.c = 1;
            }
            else if (cc.flag.c && ((a.byte & 0xf0) < 0x30) && !cc.flag.h && ((a.byte & 0x0f) > 0x09))
            {
                r.wbyte = a.byte + 0x66;
                cc.flag.c = 1;
            }
            else if (cc.flag.c && ((a.byte & 0xf0) < 0x40) && cc.flag.h && ((a.byte & 0x0f) < 0x04))
            {
                r.wbyte = a.byte + 0x66;
                cc.flag.c = 1;
            }

            cc.flag.z = (r.byte.l == 0);
            cc.flag.n = r.bit.b7;
            // cc.flag.v = !a.bit.b7 && r.bit.b7;
            a.byte = r.byte.l;
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.c);
            break;
        case 0x1A:  // Undocumented
            break;
        case 0x1B:  // ABA
            TRACEAPPEND(_T(" ABA A:%02X B:%02X"), a.byte, b.byte);
            d.byte = b.byte;
            ADD(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u, N:%1u Z:%1u V:1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x1C:  // Undocumented
        case 0x1D:  // Undocumented
        case 0x1E:  // Undocumented
        case 0x1F:  // Undocumented
            break;

        case 0x20:  // BRA
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BRA %02X"), d.byte);
            BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x21:  // Undocumented
            break;
        case 0x22:  // BHI
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BHI %02X Z:%1u C:%1u"), d.byte, cc.flag.z, cc.flag.c);
            if (!(cc.flag.c || cc.flag.z))  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x23:  // BLS
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BLS %02X Z:%1u C:%1u"), d.byte, cc.flag.z, cc.flag.c);
            if (cc.flag.c || cc.flag.z)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x24:  // BCC
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BCC %02X C:%1u"), d.byte, cc.flag.c);
            if (!cc.flag.c)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x25:  // BCS
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BCS %02X C:%1u"), d.byte, cc.flag.c);
            if (cc.flag.c)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x26:  // BNE
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BNE %02X Z:%1u"), d.byte, cc.flag.z);
            if (!cc.flag.z)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x27:  // BEQ
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BEQ %02X Z:%1u"), d.byte, cc.flag.z);
            if (cc.flag.z)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x28:  // BVC
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BVC %02X V:%1u"), d.byte, cc.flag.v);
            if (!cc.flag.v)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x29:  // BVS
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BVS %02X V:%1u"), d.byte, cc.flag.v);
            if (cc.flag.v)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x2A:  // BPL
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BPL %02X N:%1u"), d.byte, cc.flag.n);
            if (!cc.flag.n)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x2B:  // BMI
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BMI %02X N:%1u"), d.byte, cc.flag.n);
            if (cc.flag.n)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x2C:  // BGE
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BGE %02X N:%1u V:%1u"), d.byte, cc.flag.n, cc.flag.v);
            if (cc.flag.n == cc.flag.v)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x2D:  // BLT
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BLT %02X N:%1u V:%1u"), d.byte, cc.flag.n, cc.flag.v);
            if (cc.flag.n != cc.flag.v)  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x2E:  // BGT
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BGT %02X N:%1u Z:%1u V:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            if (!(cc.flag.z || (cc.flag.n != cc.flag.v)))  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x2F:  // BLE
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BLE %02X N:%1u Z:%1u V:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            if (cc.flag.z || (cc.flag.n != cc.flag.v))  BRANCH
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;

        case 0x30:  // TSX
            TRACEAPPEND(_T(" TSX S:%04X"), sp.wbyte);
            x.wbyte = sp.wbyte + 1;
            TRACEAPPEND(_T(" -> X:%04X"), x.wbyte);
            break;
        case 0x31:  // INS
            TRACEAPPEND(_T(" INS S:%04X"), sp.wbyte);
            sp.wbyte++;
            TRACEAPPEND(_T(" -> S:%04X"), sp.wbyte);
            break;
        case 0x32:  // PULA
            TRACEAPPEND(_T(" PULA"));
            p_sbc6800->Read(++sp.wbyte, &(a.byte));
            TRACEAPPEND(_T(" -> A:%02X"), a.byte);
            break;
        case 0x33:  // PULB
            TRACEAPPEND(_T(" PULB"));
            p_sbc6800->Read(++sp.wbyte, &(b.byte));
            TRACEAPPEND(_T(" -> B:%02X"), b.byte);
            break;
        case 0x34:  // DES
            TRACEAPPEND(_T(" DES S:%04X"), sp.wbyte);
            sp.wbyte--;
            TRACEAPPEND(_T(" -> S:%04X"), sp.wbyte);
            break;
        case 0x35:  // TXS
            TRACEAPPEND(_T(" TXS X:%04X"), x.wbyte);
            sp.wbyte = x.wbyte - 1;
            TRACEAPPEND(_T(" -> S:%04X"), sp.wbyte);
            break;
        case 0x36:  // PSHA
            TRACEAPPEND(_T(" PSHA A:%02X"), a.byte);
            p_sbc6800->Write(sp.wbyte--, a.byte);
            break;
        case 0x37:  // PSHB
            TRACEAPPEND(_T(" PSHB B:%02X"), b.byte);
            p_sbc6800->Write(sp.wbyte--, b.byte);
            break;
        case 0x38:  // Undocumented
            break;
        case 0x39:  // RTS
            TRACEAPPEND(_T(" RTS"));
            p_sbc6800->Read(++sp.wbyte, &(pc.byte.h));
            p_sbc6800->Read(++sp.wbyte, &(pc.byte.l));
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x3A:  // Undocumented
            break;
        case 0x3B:  // RTI
            TRACEAPPEND(_T(" RTI"));
            p_sbc6800->Read(++sp.wbyte, &(cc.byte));
            cc.bit.b6 = 1;
            cc.bit.b7 = 1;
            p_sbc6800->Read(++sp.wbyte, &(b.byte));
            p_sbc6800->Read(++sp.wbyte, &(a.byte));
            p_sbc6800->Read(++sp.wbyte, &(x.byte.h));
            p_sbc6800->Read(++sp.wbyte, &(x.byte.l));
            p_sbc6800->Read(++sp.wbyte, &(pc.byte.h));
            p_sbc6800->Read(++sp.wbyte, &(pc.byte.l));
            // cc.flag.i = 0;
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x3C:  // Undocumented
        case 0x3D:  // Undocumented
            break;
        case 0x3E:  // WAI
            TRACEAPPEND(_T(" WAI"));
            p_sbc6800->Write(sp.wbyte--, pc.byte.l);
            p_sbc6800->Write(sp.wbyte--, pc.byte.h);
            p_sbc6800->Write(sp.wbyte--, x.byte.l);
            p_sbc6800->Write(sp.wbyte--, x.byte.h);
            p_sbc6800->Write(sp.wbyte--, a.byte);
            p_sbc6800->Write(sp.wbyte--, b.byte);
            p_sbc6800->Write(sp.wbyte--, cc.byte);
            WAI = TRUE;
            break;
        case 0x3F:  // SWI
            TRACEAPPEND(_T(" SWI"));
            p_sbc6800->Write(sp.wbyte--, pc.byte.l);
            p_sbc6800->Write(sp.wbyte--, pc.byte.h);
            p_sbc6800->Write(sp.wbyte--, x.byte.l);
            p_sbc6800->Write(sp.wbyte--, x.byte.h);
            p_sbc6800->Write(sp.wbyte--, a.byte);
            p_sbc6800->Write(sp.wbyte--, b.byte);
            p_sbc6800->Write(sp.wbyte--, cc.byte);
            cc.flag.i = 1;
            p_sbc6800->Read(0xFFFA, &(pc.byte.h));
            p_sbc6800->Read(0xFFFB, &(pc.byte.l));
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;

        case 0x40:  // NEGA
            TRACEAPPEND(_T(" NEGA A:%02X"), a.byte)
            NEG(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c)
            break;
        case 0x41:  // Undocumented
        case 0x42:  // Undocumented
            break;
        case 0x43:  // COMA
            TRACEAPPEND(_T(" COMA A:%02X"), a.byte);
            COM(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x44:  // LSRA
            TRACEAPPEND(_T(" LSRA A:%02X"), a.byte);
            LSR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x45:  // Undocumented
            break;
        case 0x46:  // RORA
            TRACEAPPEND(_T(" RORA A:%02X"), a.byte);
            ROR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x47:  // ASRA
            TRACEAPPEND(_T(" ASRA A:%02X"), a.byte);
            ASR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x48:  // ASLA
            TRACEAPPEND(_T(" ALSA A:%02X"), a.byte);
            ASL(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x49:  // ROLA
            TRACEAPPEND(_T(" LSRA A:%02X"), a.byte);
            ROL(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x4A:  // DECA
            TRACEAPPEND(_T(" DECA A:%02X"), a.byte);
            DEC(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x4B:  // Undocumented
            break;
        case 0x4C:  // INCA
            TRACEAPPEND(_T(" INCA A:%02X"), a.byte);
            INC(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x4D:  // TSTA
            TRACEAPPEND(_T(" TSTA A:%02X"), a.byte);
            TST(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x4E:  // Undocumented
            break;
        case 0x4F:  // CLRA
            TRACEAPPEND(_T(" CLRA A:%02X"), a.byte);
            CLR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;

        case 0x50:  // NEGB
            TRACEAPPEND(_T(" NEGB B:%02X"), b.byte);
            NEG(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x51:  // Undocumented
        case 0x52:  // Undocumented
            break;
        case 0x53:  // COMB
            TRACEAPPEND(_T(" COMB B:%02X"), b.byte);
            COM(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x54:  // LSRB
            TRACEAPPEND(_T(" LSRB B:%02X"), b.byte);
            LSR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x55:  // Undocumented
            break;
        case 0x56:  // RORB
            TRACEAPPEND(_T(" RORB B:%02X C:%1u"), b.byte, cc.flag.c);
            ROR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x57:  // ASRB
            TRACEAPPEND(_T(" ASRB B:%02X"), b.byte);
            ASR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x58:  // ASLB
            TRACEAPPEND(_T(" ASLB B:%02X"), b.byte);
            ASL(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x59:  // ROLB
            TRACEAPPEND(_T(" ROLB B:%02X C:%1u"), b.byte, cc.flag.c);
            ROL(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x5A:  // DECB
            TRACEAPPEND(_T(" DECB B:%02X"), b.byte);
            DEC(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x5B:  // Undocumented
            break;
        case 0x5C:  // INCB
            TRACEAPPEND(_T(" INCB B:%02X"), b.byte);
            INC(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x5D:  // TSTB
            TRACEAPPEND(_T(" TSTB B:%02X"), b.byte);
            TST(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x5E:  // Undocumented
            break;
        case 0x5F:  // CLRB
            if (p_sbc6800->trace)
            TRACEAPPEND(_T(" CLRB B:%02X"), b.byte);
            CLR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;

        case 0x60:  // NEG d,X
            TRACEAPPEND(_T(" NEG"));
            INDEXED
            NEG(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x61:  // Undocumented
        case 0x62:  // Undocumented
            break;
        case 0x63:  // COM d,X
            TRACEAPPEND(_T(" COM"));
            INDEXED
            COM(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x64:  // LSR d,X
            TRACEAPPEND(_T(" LSR"));
            INDEXED
            LSR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x65:  // Undocumented
            break;
        case 0x66:  // ROR d,X
            TRACEAPPEND(_T(" ROR"));
            INDEXED
            ROR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c)
            break;
        case 0x67:  // ASR d,X
            TRACEAPPEND(_T(" ASR"));
            INDEXED
            ASR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c)
            break;
        case 0x68:  // ASL d,X
            TRACEAPPEND(_T(" ASL"));
            INDEXED
            ASL(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c)
            break;
        case 0x69:  // ROL d,X
            TRACEAPPEND(_T(" ROL"));
            INDEXED
            ROL(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c)
            break;
        case 0x6A:  // DEC d,X
            TRACEAPPEND(_T(" DEC"));
            INDEXED
            DEC(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x6B:  // Undocumented
            break;
        case 0x6C:  // INC d,X
            TRACEAPPEND(_T(" INC"));
            INDEXED
            INC(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x6D:  // TST d,X
            TRACEAPPEND(_T(" TST"));
            INDEXED
            TST(d)
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x6E:  // JMP d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" JMP %02X,X X:%04X"), d.byte, x.wbyte);
            pc.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x6F:  // CLR d,X
            TRACEAPPEND(_T(" CLR"));
            INDEXED
            CLR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;

        case 0x70:  // NEG w
            TRACEAPPEND(_T(" NEG"));
            EXTENDED
            NEG(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x71:  // Undocumented
        case 0x72:  // Undocumented
            break;
        case 0x73:  // COM w
            TRACEAPPEND(_T(" COM"));
            EXTENDED
            COM(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x74:  // LSR w
            TRACEAPPEND(_T(" LSR"));
            EXTENDED
            LSR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x75:  // Undocumented
            break;
        case 0x76:  // ROR w
            TRACEAPPEND(_T(" ROR"));
            EXTENDED
            ROR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x77:  // ASR w
            TRACEAPPEND(_T(" ASR"));
            EXTENDED
            ASR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x78:  // ASL w
            TRACEAPPEND(_T(" ASL"));
            EXTENDED
            ASL(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x79:  // ROL w
            TRACEAPPEND(_T(" ROL"));
            EXTENDED
            ROL(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u C:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x7A:  // DEC w
            TRACEAPPEND(_T(" DEC"));
            EXTENDED
            DEC(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x7B:  // Undocumented
            break;
        case 0x7C:  // INC w
            TRACEAPPEND(_T(" INC"));
            EXTENDED
            INC(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            TRACEAPPEND(_T(" -> D:%02X N:%1u Z:%1u V:%1u")
                , d.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x7D:  // TST w
            TRACEAPPEND(_T(" TST"));
            EXTENDED
            TST(d)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x7E:  // JMP w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" JMP %04X"), w.wbyte);
            pc.wbyte = w.wbyte;
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0x7F:  // CLR w
            TRACEAPPEND(_T(" CLR"));
            EXTENDED
            CLR(d)
            p_sbc6800->Write(w.wbyte, d.byte);
            break;

        case 0x80:  // SUBA #d
            TRACEAPPEND(_T(" SUBA"));
            IMMEDIATEA
            SUB(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x81:  // CMPA #d
            TRACEAPPEND(_T(" CMPA"));
            IMMEDIATEA
            CMP(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x82:  // SBCA #d
            TRACEAPPEND(_T(" SBCA"));
            IMMEDIATEA
            SBC(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x83:  // Undocumented
            break;
        case 0x84:  // ANDA #d
            TRACEAPPEND(_T(" ANDA"));
            IMMEDIATEA
            AND(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x85:  // BITA #d
            TRACEAPPEND(_T(" BITA"));
            IMMEDIATEA
            BIT(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u"), cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x86:  // LDAA #d
            TRACEAPPEND(_T(" LDAA"));
            IMMEDIATEA
            LDA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x87:  // Undocumented - STAA #d
            TRACEAPPEND(_T(" STAA"));
            w.wbyte = pc.wbyte++;
            STA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x88:  // EORA #d
            TRACEAPPEND(_T(" EORA"));
            IMMEDIATEA
            EOR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x89:  // ADCA #d
            TRACEAPPEND(_T(" ADCA"));
            IMMEDIATEA
            ADC(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x8A:  // ORAA #d
            TRACEAPPEND(_T(" ORAA"));
            IMMEDIATEA
            ORA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x8B:  // ADDA #d
            TRACEAPPEND(_T(" ADDA"));
            IMMEDIATEA
            ADD(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x8C:  // CPX #w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            r.wbyte = x.wbyte - w.wbyte;
            TRACEAPPEND(_T(" CPX %04X X:%04X"), w.wbyte, x.wbyte);
            cc.flag.z = (r.wbyte == 0);
            cc.flag.n = r.bit.b15;
            cc.flag.v = (x.bit.b15 && !w.bit.b15 && !r.bit.b15) || (!x.bit.b15 && w.bit.b15 && r.bit.b15);
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x8D:  // BSR d
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" BSR %02X"), d.byte);
            p_sbc6800->Write(sp.wbyte--, pc.byte.l);
            p_sbc6800->Write(sp.wbyte--, pc.byte.h);
            BRANCH
            TRACEAPPEND(_T(" PC:%04X"), pc.wbyte);
            break;
        case 0x8E:  // LDS #w
            p_sbc6800->Read(pc.wbyte++, &(sp.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(sp.byte.l));
            TRACEAPPEND(_T(" LDS #%04X"), sp.wbyte);
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.n = sp.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> S:%04X N:%1u Z:%1u V:%1u")
                , sp.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x8F:  // Undocumented - STS #w
            TRACEAPPEND(_T(" STS #%04X"), sp.wbyte);
            p_sbc6800->Write(pc.wbyte++, sp.byte.h);
            p_sbc6800->Write(pc.wbyte++, sp.byte.l);
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.n = sp.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> S:%04X N:%1u Z:%1u V:%1u")
                , sp.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0x90:  // SUBA d
            TRACEAPPEND(_T(" SUBA"));
            DIRECTA
            SUB(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x91:  // CMPA d
            TRACEAPPEND(_T(" CMPA"));
            DIRECTA
            CMP(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x92:  // SBCA d
            TRACEAPPEND(_T(" SBCA"));
            DIRECTA
            SBC(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x93:  // Undocumented
            break;
        case 0x94:  // ANDA d
            TRACEAPPEND(_T(" ANDA"));
            DIRECTA
            AND(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x95:  // BITA d
            TRACEAPPEND(_T(" BITA"));
            DIRECTA
            BIT(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x96:  // LDAA d
            TRACEAPPEND(_T(" LDAA"));
            DIRECTA
            LDA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x97:  // STAA d
            TRACEAPPEND(_T(" STAA"));
            DIRECTA
            STA(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x98:  // EORA d
            TRACEAPPEND(_T(" EORA"));
            DIRECTA
            EOR(a)
            TRACEAPPEND(_T(" -> A:%04X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x99:  // ADCA d
            TRACEAPPEND(_T(" ADCA"));
            DIRECTA
            ADC(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x9A:  // ORAA d
            TRACEAPPEND(_T(" ORAA"));
            DIRECTA
            ORA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x9B:  // ADDA d
            TRACEAPPEND(_T(" ADDA"));
            DIRECTA
            ADD(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0x9C:  // CPX d
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            p_sbc6800->Read(d.byte++, &(w.byte.h));
            p_sbc6800->Read(d.byte++, &(w.byte.l));
            r.wbyte = x.wbyte - w.wbyte;
            TRACEAPPEND(_T(" CPX %02X X:%04X W:%04X"), d.byte, x.wbyte, w.wbyte);
            cc.flag.z = (r.wbyte == 0);
            cc.flag.n = r.bit.b15;
            cc.flag.v = (x.bit.b15 && !w.bit.b15 && !r.bit.b15)
                || (!x.bit.b15 && w.bit.b15 && r.bit.b15);
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x9D:  // Undocumented
            break;
        case 0x9E:  // LDS d
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" LDS %02X"), d.byte);
            p_sbc6800->Read(d.byte++, &(sp.byte.h));
            p_sbc6800->Read(d.byte++, &(sp.byte.l));
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.n = sp.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> SP:%04X N:%1u Z:%1u V:%1u")
                , sp.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0x9F:  // STS d
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" STS %02X SP:%04X"), d.byte, sp.wbyte);
            p_sbc6800->Write(d.byte++, sp.byte.h);
            p_sbc6800->Write(d.byte++, sp.byte.l);
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.n = sp.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u"), cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0xA0:  // SUBA d,X
            TRACEAPPEND(_T(" SUBA"));
            INDEXEDA
            SUB(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xA1:  // CMPA d,X
            TRACEAPPEND(_T(" CMPA"));
            INDEXEDA
            CMP(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xA2:  // SBCA d,X
            TRACEAPPEND(_T(" SBCA"));
            INDEXEDA
            SBC(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xA3:  // Undocumented
            break;
        case 0xA4:  // ANDA d,X
            TRACEAPPEND(_T(" ANDA"));
            INDEXEDA
            AND(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xA5:  // BITA d,X
            TRACEAPPEND(_T(" BITA"));
            INDEXEDA
            BIT(a)
            break;
        case 0xA6:  // LDAA d,X
            TRACEAPPEND(_T(" LDAA"));
            INDEXEDA
            LDA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%01u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xA7:  // STAA d,X
            TRACEAPPEND(_T(" STAA"));
            INDEXEDA
            STA(a)
            break;
        case 0xA8:  // EORA d,X
            TRACEAPPEND(_T(" EORA"));
            INDEXEDA
            EOR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%01u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xA9:  // ADCA d,X
            TRACEAPPEND(_T(" ADCA"));
            INDEXEDA
            ADC(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xAA:  // ORAA d,X
            TRACEAPPEND(_T(" ORAA"));
            INDEXEDA
            ORA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xAB:  // ADDA d,X
            TRACEAPPEND(_T(" ADDA"));
            INDEXEDA
            ADD(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xAC:  // CPX d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            w.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" CPX %02X,X X:%04X %02X+X:%04X")
                , d.byte, x.wbyte, d.byte, w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(r.byte.h));
            p_sbc6800->Read(w.wbyte++, &(r.byte.l));
            w.wbyte = r.wbyte;
            TRACEAPPEND(_T(" W:%04X"), x.wbyte);
            r.wbyte = x.wbyte - w.wbyte;
            cc.flag.z = (r.wbyte == 0);
            cc.flag.n = r.bit.b15;
            cc.flag.v = (x.bit.b15 && !w.bit.b15 && !r.bit.b15)
                || (!x.bit.b15 && w.bit.b15 && r.bit.b15);
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xAD:  // JSR d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            p_sbc6800->Write(sp.wbyte--, pc.byte.l);
            p_sbc6800->Write(sp.wbyte--, pc.byte.h);
            pc.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" JSR %02X,X X:%04X %02X+X:%04X -> PC:%04X")
                , d.byte, x.wbyte, d.byte, pc.wbyte, pc.wbyte);
            break;
        case 0xAE:  // LDS d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            w.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" STS %02X,X X:%04X %02X+X:%04X")
                , d.byte, x.wbyte, d.byte, w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(sp.byte.h));
            p_sbc6800->Read(w.wbyte++, &(sp.byte.l));
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.n = sp.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> S:%04X N:%1u Z:%1u V:%1u")
                , sp.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xAF:  // STS d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            w.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" STS %02X,X X:%04X %02X+X:%04X S:%04X")
                , d.byte, x.wbyte, d.byte, w.wbyte, sp.wbyte);
            p_sbc6800->Write(w.wbyte++, sp.byte.h);
            p_sbc6800->Write(w.wbyte++, sp.byte.l);
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.n = sp.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0xB0:  // SUBA w 
            TRACEAPPEND(_T(" SUBA"));
            EXTENDEDA
            SUB(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
            break;
        case 0xB1:  // CMPA w 
            TRACEAPPEND(_T(" CMPA"));
            EXTENDEDA
            CMP(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xB2:  // SBCA w
            TRACEAPPEND(_T(" SBCA"));
            EXTENDEDA
            SBC(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xB3:  // Undocumented
            break;
        case 0xB4:  // ANDA w
            TRACEAPPEND(_T(" ANDA"));
            EXTENDEDA
            AND(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xB5:  // BITA w
            TRACEAPPEND(_T(" BITA"));
            EXTENDEDA
            BIT(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xB6:  // LDAA w
            TRACEAPPEND(_T(" LDAA"));
            EXTENDEDA
            LDA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xB7:  // STAA w
            TRACEAPPEND(_T(" STAA"));
            EXTENDEDA
            STA(a)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xB8:  // EORA w
            TRACEAPPEND(_T(" EORA"));
            EXTENDEDA
            EOR(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xB9:  // ADCA w
            TRACEAPPEND(_T(" ADCA"));
            EXTENDEDA
            ADC(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xBA:  // ORAA w
            TRACEAPPEND(_T(" ORAA"));
            EXTENDEDA
            ORA(a)
            TRACEAPPEND(_T(" -> A:%02X N:%1u Z:%1u V:%1u")
                , a.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xBB:  // ADDA w
            TRACEAPPEND(_T(" ADDA"));
            EXTENDEDA
            ADD(a)
            TRACEAPPEND(_T(" -> A:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , a.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xBC:  // CPX w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" CPX %04X"), w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(r.byte.h));
            p_sbc6800->Read(w.wbyte++, &(r.byte.l));
            w.wbyte = r.wbyte;
            TRACEAPPEND(_T(" X:%04X W:%04X"), x.wbyte, w.wbyte);
            r.wbyte = x.wbyte - w.wbyte;
            cc.flag.z = (r.wbyte == 0);
            cc.flag.n = r.bit.b15;
            cc.flag.v = (x.bit.b15 && !w.bit.b15 && !r.bit.b15)
                || (!x.bit.b15 && w.bit.b15 && r.bit.b15);
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xBD:  // JSR w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" JSR %04X"), w.wbyte);
            p_sbc6800->Write(sp.wbyte--, pc.byte.l);
            p_sbc6800->Write(sp.wbyte--, pc.byte.h);
            pc.wbyte = w.wbyte;
            TRACEAPPEND(_T(" -> PC:%04X"), pc.wbyte);
            break;
        case 0xBE:  // LDS w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" LDS %04X"), w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(sp.byte.h));
            p_sbc6800->Read(w.wbyte++, &(sp.byte.l));
            cc.flag.n = sp.bit.b7;
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.v = 0;
            TRACEAPPEND(_T(" S:%04X N:%1u Z:%1u V:%1u")
                , sp.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xBF:  // STS w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" STS %04X S:%04X"), w.wbyte, sp.wbyte);
            p_sbc6800->Write(w.wbyte++, sp.byte.h);
            p_sbc6800->Write(w.wbyte++, sp.byte.l);
            cc.flag.n = sp.bit.b7;
            cc.flag.z = (sp.wbyte == 0);
            cc.flag.v = 0;
            TRACEAPPEND(_T(" N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0xC0:  // SUBB #d
            TRACEAPPEND(_T(" SUBB"));
            IMMEDIATEB
            SUB(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xC1:  // CMPB #d
            TRACEAPPEND(_T(" CMPB"));
            IMMEDIATEB
            CMP(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xC2:  // SBCB #d
            TRACEAPPEND(_T(" SBCB"));
            IMMEDIATEB
            SBC(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xC3:  // Undocumented
            break;
        case 0xC4:  // ANDB #d
            TRACEAPPEND(_T(" ANDB"));
            IMMEDIATEB
            AND(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xC5:  // BITB #d
            TRACEAPPEND(_T(" BITB"));
            IMMEDIATEB
            BIT(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xC6:  // LDAB #d
            TRACEAPPEND(_T(" LDAB"));
            IMMEDIATEB
            LDA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xC7:  // Undocumented - STAB
            TRACEAPPEND(_T(" STAB"));
            w.wbyte = pc.wbyte++;
            STA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xC8:  // EORB #d
            TRACEAPPEND(_T(" EORB"));
            IMMEDIATEB
            EOR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xC9:  // ADCB #d
            TRACEAPPEND(_T(" ADCB"));
            IMMEDIATEB
            ADC(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xCA:  // ORAB #d
            TRACEAPPEND(_T(" ORAB"));
            IMMEDIATEB
            ORA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xCB:  // ADDB #d
            TRACEAPPEND(_T(" ADDB"));
            IMMEDIATEB
            ADD(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xCC:  // Undocumented
        case 0xCD:  // Undocumented
            break;
        case 0xCE:  // LDX #w
            p_sbc6800->Read(pc.wbyte++, &(x.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(x.byte.l));
            TRACEAPPEND(_T(" LDX #%04X"), x.wbyte);
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> X:%04X N:%1u Z:%1u V:%1u")
                , x.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xCF:  // Undocumented - STX
            TRACEAPPEND(_T(" STX #%04X"), x.wbyte);
            p_sbc6800->Write(pc.wbyte++, x.byte.h);
            p_sbc6800->Write(pc.wbyte++, x.byte.l);
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> X:%04X N:%1u Z:%1u V:%1u")
                , x.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0xD0:  // SUBB d
            TRACEAPPEND(_T(" SUBB"));
            DIRECTB
            SUB(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xD1:  // CMPB d
            TRACEAPPEND(_T(" CMPB"));
            DIRECTB
            CMP(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xD2:  // SBCB d
            TRACEAPPEND(_T(" SBCB"));
            DIRECTB
            SBC(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xD3:  // Undocumented
            break;
        case 0xD4:  // ANDB d
            TRACEAPPEND(_T(" ANDB"));
            DIRECTB
            AND(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xD5:  // BITB d
            TRACEAPPEND(_T(" BITB"));
            DIRECTB
            BIT(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xD6:  // LDAB d
            TRACEAPPEND(_T(" LDAB"));
            DIRECTB
            LDA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xD7:  // STAB d
            TRACEAPPEND(_T(" STAB"));
            DIRECTB
            STA(b)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xD8:  // EORB d
            TRACEAPPEND(_T(" EORB"));
            DIRECTB
            EOR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xD9:  // ADCB d
            TRACEAPPEND(_T(" ADCB"));
            DIRECTB
            ADC(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xDA:  // ORAB d
            TRACEAPPEND(_T(" ORAB"));
            DIRECTB
            ORA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xDB:  // ADDB d
            TRACEAPPEND(_T(" ADDB"));
            DIRECTB
            ADD(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xDC:  // Undocumented
        case 0xDD:  // Undocumented
            break;
        case 0xDE:  // LDX d
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" LDX %02X"), d.byte);
            p_sbc6800->Read(d.byte++, &(x.byte.h));
            p_sbc6800->Read(d.byte++, &(x.byte.l));
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> X:%04X N:%1u Z:%1u V:%1u")
                , x.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xDF:  // STX d
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            TRACEAPPEND(_T(" STX %02X X:%04X"), d.byte, x.wbyte);
            p_sbc6800->Write(d.byte++, x.byte.h);
            p_sbc6800->Write(d.byte++, x.byte.l);
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0xE0:  // SUBB d,X
            TRACEAPPEND(_T(" SUBB"));
            INDEXEDB
            SUB(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xE1:  // CMPB d,X
            TRACEAPPEND(_T(" CMPB"));
            INDEXEDB
            CMP(b)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u C:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xE2:  // SBCB d,X
            TRACEAPPEND(_T(" SBCB"));
            INDEXEDB
            SBC(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xE3:  // Undocumented
            break;
        case 0xE4:  // ANDB d,X
            TRACEAPPEND(_T(" ANDB"));
            INDEXEDB
            AND(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xE5:  // BITB d,X
            TRACEAPPEND(_T(" BITB"));
            INDEXEDB
            BIT(b)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xE6:  // LDAB d,X
            TRACEAPPEND(_T(" LDAB"));
            INDEXEDB
            LDA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xE7:  // STAB d,X
            TRACEAPPEND(_T(" STAB"));
            INDEXEDB
            STA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xE8:  // EORB d,X
            TRACEAPPEND(_T(" EORB"));
            INDEXEDB
            EOR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xE9:  // ADCB d,X
            TRACEAPPEND(_T(" ADCB"));
            INDEXEDB
            ADC(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xEA:  // ORAB d,X
            TRACEAPPEND(_T(" ORAB"));
            INDEXEDB
            ORA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xEB:  // ADDB d,X
            TRACEAPPEND(_T(" ADDB"));
            INDEXEDB
            ADD(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xEC:  // Undocumented - CPX d,X - To deceive Universal Monitor
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            w.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" CPX %02X,X X:%04X %02X+X:%04X")
                , d.byte, x.wbyte, d.byte, w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(r.byte.h));
            p_sbc6800->Read(w.wbyte++, &(r.byte.l));
            w.wbyte = r.wbyte;
            TRACEAPPEND(_T(" W:%04X"), x.wbyte);
            r.wbyte = x.wbyte - w.wbyte;
            cc.flag.z = (r.wbyte == 0);
            cc.flag.n = r.bit.b15;
            cc.flag.v = (x.bit.b15 && !w.bit.b15 && !r.bit.b15)
                || (!x.bit.b15 && w.bit.b15 && r.bit.b15);
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xED:  // Undocumented
            break;
        case 0xEE:  // LDX d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            w.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" LDX %02X,X X:%04X %02X+X:%04X")
                , d.byte, x.wbyte, d.byte, w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(x.byte.h));
            p_sbc6800->Read(w.wbyte++, &(x.byte.l));
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" X:%04X N:%1u Z:%1u V:%1u")
                , x.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xEF:  // STX d,X
            p_sbc6800->Read(pc.wbyte++, &(d.byte));
            w.wbyte = x.wbyte + d.byte;
            TRACEAPPEND(_T(" STX %02X,X X:%04X %02X+X:%04X")
                , d.byte, x.wbyte, d.byte, w.wbyte);
            p_sbc6800->Write(w.wbyte++, x.byte.h);
            p_sbc6800->Write(w.wbyte++, x.byte.l);
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;

        case 0xF0:  // SUBB w
            TRACEAPPEND(_T(" SUBB"));
            EXTENDEDB
            SUB(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xF1:  // CMPB w
            TRACEAPPEND(_T(" CMPB"));
            EXTENDEDB
            CMP(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xF2:  // SBCB w
            TRACEAPPEND(_T(" SBCB"));
            EXTENDEDB
            SBC(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xF3:  // Undocumented
            break;
        case 0xF4:  // ANDB w
            TRACEAPPEND(_T(" ANDB"));
            EXTENDEDB
            AND(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xF5:  // BITB w
            TRACEAPPEND(_T(" BITB"));
            EXTENDEDB
            BIT(b)
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xF6:  // LDAB w
            TRACEAPPEND(_T(" LDAB"));
            EXTENDEDB
            LDA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xF7:  // STAB w
            TRACEAPPEND(_T(" STAB"));
            EXTENDEDB
            STA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xF8:  // EORB w
            TRACEAPPEND(_T(" EORB"));
            EXTENDEDB
            EOR(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xF9:  // ADCB w
            TRACEAPPEND(_T(" ADCB"));
            EXTENDEDB
            ADC(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xFA:  // ORAB w
            TRACEAPPEND(_T(" ORAB"));
            EXTENDEDB
            ORA(b)
            TRACEAPPEND(_T(" -> B:%02X N:%1u Z:%1u V:%1u")
                , b.byte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xFB:  // ADDB w
            TRACEAPPEND(_T(" ADDB"));
            EXTENDEDB
            ADD(b)
            TRACEAPPEND(_T(" -> B:%02X H:%1u N:%1u Z:%1u V:%1u C:%1u")
                , b.byte, cc.flag.h, cc.flag.n, cc.flag.z, cc.flag.v, cc.flag.c);
            break;
        case 0xFC:  // Undocumented
        case 0xFD:  // Undocumented
            break;
        case 0xFE:  // LDX w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" LDX %04X"), w.wbyte);
            p_sbc6800->Read(w.wbyte++, &(x.byte.h));
            p_sbc6800->Read(w.wbyte++, &(x.byte.l));
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> X:%04X N:%1u Z:%1u V:%1u")
                , x.wbyte, cc.flag.n, cc.flag.z, cc.flag.v);
            break;
        case 0xFF:  // STX w
            p_sbc6800->Read(pc.wbyte++, &(w.byte.h));
            p_sbc6800->Read(pc.wbyte++, &(w.byte.l));
            TRACEAPPEND(_T(" STX %04X X:%04X"), w.wbyte, x.wbyte);
            p_sbc6800->Write(w.wbyte++, x.byte.h);
            p_sbc6800->Write(w.wbyte++, x.byte.l);
            cc.flag.z = (x.wbyte == 0);
            cc.flag.n = x.bit.b15;
            cc.flag.v = 0;
            TRACEAPPEND(_T(" -> N:%1u Z:%1u V:%1u")
                , cc.flag.n, cc.flag.z, cc.flag.v);
            break;
    }
    TRACEWRITE;  // Trace Log ファイル出力
}

