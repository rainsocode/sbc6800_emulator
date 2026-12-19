// SBC6800 本体

#pragma once
#include "pch.h"
#include "sbc6800.h"
#include <thread>   // 50μs待つ用
#include <chrono>   // 50μs待つ用

CSBC6800::CSBC6800()
{ 
    p_sio = new CSIO();
    p_sio->p_sbc6800 = this;
    p_acia = new CACIA;
    p_acia->p_sbc6800 = this;
    p_mpu = new CMPU;
    p_mpu->p_sbc6800 = this;
    p_ram = new CRAM();
    p_rom = new CROM();
}

CSBC6800::~CSBC6800()
{ 
    delete p_sio;
    delete p_acia;
    delete p_mpu;
    delete p_ram;
    delete p_rom;
}

void CSBC6800::Assembly()
{
}


void CSBC6800::Execute()
{
    int i, j;
    int Counter = 0;

    Continue = TRUE;
    while (!p_sio->PortSelectionChanged) {}  // COMポートが指定されるのを待つ
    p_sio->Initialize();
    p_acia->Reset();
    p_mpu->Reset();
    while(Continue)
    {

            CheckPortSelection();
            CheckHexFile();

            std::this_thread::sleep_for(std::chrono::microseconds(3));  // 3μs待つ

            for (j = 0; j < 20; j++)
            {
                for (i = 0; i < 100; i++)  p_mpu->Proceed();

                p_acia->Transmit(); // 100回に1回、送信チェックする
                p_sio->Recieve();  // 100回に1回、受信チェックする
            }
        
    }
    p_sio->Finalize();
}


void CSBC6800::TraceOn()
{
    if (!outfile.Open(_T("trace.txt"), CFile::modeCreate | CFile::modeWrite)) {
        trace = 0;
        return;
    }
    trace = 1;
}

void CSBC6800::TraceOff()
{
    trace = 0;
    if (outfile.m_hFile != CFile::hFileNull) {
        try {
            outfile.Close();
        }
        catch (...) {
            outfile.m_hFile = CFile::hFileNull;
            outfile.m_pStream = nullptr;
        }
    }
}

void CSBC6800::TraceWrite(CString message)
{
    if (trace && outfile.m_hFile != CFile::hFileNull)
    {
        outfile.WriteString(message);
    }
}

BOOL CSBC6800::Read(WORD address, BYTE* p_datum)
{
    // if ((address & 0xE000) == 0x0000) {  // 8kB
    if ((address & 0x8000) == 0x0000) {  // 32kB
        p_ram->Read(address, p_datum);
        return TRUE;
    }
    else if ((address & 0xFFFE) == 0x8018)
    {
        p_acia->Read(address - 0x8018, p_datum);
        return TRUE;
    }
    else if ((address & 0xE000) == 0xE000)
    {
        p_rom->Read(address - 0xE000, p_datum);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


void CSBC6800::SetPortSelection(int selection)
{
    p_sio->PortSelection = selection;
    p_sio->PortSelectionChanged = TRUE;
}


void CSBC6800::CheckPortSelection()
{
    p_sio->CheckPortSelection();
}


void CSBC6800::SetHexFile(CString fileName)
{
    HexFile = fileName;
    HexFileChanged = TRUE;
}


void CSBC6800::CheckHexFile()
{
    CStdioFile infile;
    CString oneline;
    CString whole;

    if (HexFileChanged)
    {
        if (infile.Open(HexFile, CFile::modeRead))
        {
            whole = _T("");
            while (infile.ReadString(oneline))
            {
                whole += oneline;
            }
            infile.Close();
            Install(whole);
        }
        else
        {
            Install(HELLO());
        }
        HexFileChanged = FALSE;
        p_mpu->Reset();
    }
}


// RAM または ACIA に書き込み
BOOL CSBC6800::Write(WORD address, BYTE datum)
{
    // if ((address & 0xE000) == 0x0000) {  // 8kB
    if ((address & 0x8000) == 0x0000) {  // 32kB
        p_ram->Write(address, datum);
        return TRUE;
    }
    else if ((address & 0xFFFE) == 0x8018)
    {
        p_acia->Write(address - 0x8018, datum);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


// ROM に書き込み
BOOL CSBC6800::Program(WORD address, BYTE datum)
{
    if ((address & 0xE000) == 0xE000)
    {
        p_rom->Program(address - 0xE000, datum);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


int CSBC6800::HexStrToInt(CString str)
{
    int i;
    int r = 0;
    str.MakeUpper();
    for (i = 0; i < str.GetLength(); i++)
    {
        r = r << 4;
        r += CString(_T("0123456789ABCDEF")).Find(str.GetAt(i));
    }
    return r;
}


#define W_COLON 1  // wait for :(colon)
#define W_BYTCT 2  // wait for byte count
#define W_ADDRS 3
#define W_DTYPE 4
#define W_DATA  5
#define W_CKSUM 6

void CSBC6800::Install(CString str)
{
    int i;
    int byteCount;
    int address;
    int checkSum;
    int status = W_COLON;
    i = 0;
    while (i < str.GetLength())
    {
        if (status == W_COLON && str.Mid(i,1) == ":")
        {
            status = W_BYTCT;
            i++;
        }
        else if (status == W_BYTCT)
        {
            byteCount = HexStrToInt(str.Mid(i,2));  // 16進文字列→int変換
            status = W_ADDRS;
            i += 2;
        }
        else if (status == W_ADDRS)
        {
            address = HexStrToInt(str.Mid(i,4));
            status = W_DTYPE;
            i += 4;
        }
        else if (status == W_DTYPE)
        {
            i += 2;
            status = W_DATA;
        }
        else if (status == W_DATA && byteCount > 0)
        {
            Program(address, HexStrToInt(str.Mid(i,2)));  // ROMに書き込む
            i += 2;
            address++;
            byteCount--;
            if (byteCount == 0)  status = W_CKSUM;
        }
        else if (status == W_CKSUM)
        {
            checkSum = HexStrToInt(str.Mid(i,2));
            i += 2;
            status = W_COLON;
        }
        else
        {
            i++;
        }
    }
}


CString CSBC6800::HELLO()
{
    CStdioFile infile;
    CString oneline;
    CString whole;

    if (infile.Open(_T("HELLO.HEX"), CFile::modeRead))
    {
        whole = _T("");
        while (infile.ReadString(oneline))
        {
            whole += oneline;
        }
        infile.Close();
        return whole;
    }

    // MikBUG HEX code
    return
        CString(_T(":10E00000B68018472423F6801996008110271A4CF1"))
        + CString(_T(":10E01000970096029B069704860099059703DE03F6"))
        + CString(_T(":10E02000E70096024C840F97023BB680184724FA0B"))
        + CString(_T(":10E03000B68019399600810027FA4A97000F960199"))
        + CString(_T(":10E040009B069704860099059703DE0396014C848E"))
        + CString(_T(":10E050000F9701A6000E3936B68018474724F932CB"))
        + CString(_T(":10E06000B780193936A60081002706BDE057082081"))
        + CString(_T(":10E07000F432390D0A48454C4C4F21204920414D7E"))
        + CString(_T(":10E0800020594F555220434F4D50555445522E0D57"))
        + CString(_T(":10E090000A008E1FFFCE0007DF057F00007F000112"))
        + CString(_T(":10E0A0007F00028603B780188695B780180ECEE0F1"))
        + CString(_T(":10E0B00073BDE064BDE034BDE057810D26F6860AED"))
        + CString(_T(":06E0C000BDE05720EF3B1C"))
        + CString(_T(":08FFF800E000E0C5E0C5E09265"))
        + CString(_T(":00000001FF"));
}
