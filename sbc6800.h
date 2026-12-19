// SBC6800 本体


typedef union
{
    BYTE byte;
    struct
    {
        BYTE c : 1;
        BYTE v : 1;
        BYTE z : 1;
        BYTE n : 1;
        BYTE i : 1;
        BYTE h : 1;
    } flag;
    struct
    {
        BYTE b0 : 1;
        BYTE b1 : 1;
        BYTE b2 : 1;
        BYTE b3 : 1;
        BYTE b4 : 1;
        BYTE b5 : 1;
        BYTE b6 : 1;
        BYTE b7 : 1;
    } bit;
} SREGISTER;


typedef union
{
    WORD wbyte;
    struct
    {
        BYTE l;
        BYTE h;
    } byte;
    struct
    {
        BYTE b0 : 1;
        BYTE b1 : 1;
        BYTE b2 : 1;
        BYTE b3 : 1;
        BYTE b4 : 1;
        BYTE b5 : 1;
        BYTE b6 : 1;
        BYTE b7 : 1;
        BYTE b8 : 1;
        BYTE b9 : 1;
        BYTE b10 : 1;
        BYTE b11 : 1;
        BYTE b12 : 1;
        BYTE b13 : 1;
        BYTE b14 : 1;
        BYTE b15 : 1;
    } bit;
} WREGISTER;


class CSBC6800;


class CSIO
{
public:
    CSBC6800 *p_sbc6800;
    HANDLE m_hSerial;

    BOOL Initialize();
    BOOL Finalize();
    void CheckPortSelection();
    BOOL Transmit(BYTE datum);
    BOOL Recieve();

    CString PortList[9] =
    {
        _T("\\\\.\\COM1"),
        _T("\\\\.\\COM2"),
        _T("\\\\.\\COM3"),
        _T("\\\\.\\COM4"),
        _T("\\\\.\\COM5"),
        _T("\\\\.\\COM6"),
        _T("\\\\.\\COM7"),
        _T("\\\\.\\COM8"),
        _T("\\\\.\\COM9")
    };
    int PortSelection = 0;
    BOOL PortSelectionChanged = FALSE;
};


class CACIA
{
public:
    CSBC6800 *p_sbc6800;
    BYTE transmit;
    BYTE recieve;

    union ControlRegister
    {
        BYTE byte;
        struct Control
        {
            BYTE counterDevide : 2;
            BYTE wordSelect : 3;
            BYTE transmitControl : 2;
            BYTE recieveInterrupt : 1;
        } control;
    } control;

    union StatusRegister
    {
        BYTE byte;
        struct Status
        {
            BYTE recieveDataRegisterFull : 1;
            BYTE transmitDataRegisterEmpty : 1;
            BYTE dataCarrierDetect : 1;
            BYTE clearToSend : 1;
            BYTE framingError : 1;
            BYTE recieverOverrun : 1;
            BYTE parityError : 1;
            BYTE interruptRequest : 1;
        } status;
    } status;

    void Reset();
    BOOL Transmit();
    BOOL Recieve(BYTE datum);
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);
};


#define ROMSIZE 0x2000  // 8kB

class CROM
{
public:
    BYTE * cell;

    CROM();
    ~CROM();
    
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Program(WORD address, BYTE datum);
};


// #define RAMSIZE 0x2000  // 8kB
#define RAMSIZE 0x8000  // 32kB

class CRAM
{
public:
    BYTE * cell;

    CRAM();
    ~CRAM();
    
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);
};


class CMPU
{
public:
    CSBC6800 *p_sbc6800;

    SREGISTER a;
    SREGISTER b;

    WREGISTER x;
    WREGISTER sp;
    WREGISTER pc;

    SREGISTER cc;

    BOOL WAI = FALSE;

    void Reset();
    void Proceed();
    void Interrupt();
};


class CSBC6800
{
public:
    CSBC6800();
    ~CSBC6800();

    CSIO* p_sio;
    CACIA* p_acia;
    CROM* p_rom;
    CRAM* p_ram;
    CMPU* p_mpu;

    int trace = 0;
    CStdioFile outfile;
    CString HexFile;
    BOOL HexFileChanged;
    BOOL Continue;

    void Assembly();
    void Execute();
    void TraceOn();
    void TraceOff();
    void TraceWrite(CString message);

    void Install(CString str);
    int HexStrToInt(CString str);

    void SetPortSelection(int selection);
    void CheckPortSelection();
    void SetHexFile(CString hexFile);
    void CheckHexFile();

    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);
    BOOL Program(WORD address, BYTE datum);

    CString HELLO();
};
