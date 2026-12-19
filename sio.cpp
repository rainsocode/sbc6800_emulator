// Serial I/O

#pragma once;
#include "pch.h"
#include "sbc6800.h"

/**
 * @brief シリアル通信の初期化処理を行います。
 *
 * @return 処理結果 TRUE:成功/FALSE:失敗
 */
BOOL CSIO::Initialize()
{
    // シリアルポートをオープンする。
    CString PortName = PortList[PortSelection];
    m_hSerial = CreateFile(
        PortName,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        0);

    // シリアルポートがオープンできない場合
    if (m_hSerial == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }

    // シリアルポートの通信条件を取得します。
    DCB dcb;
    ZeroMemory(&dcb, sizeof(dcb));
    if (!GetCommState(m_hSerial, &dcb))
    {
        // シリアルポートの通信条件が取得できない場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信の入出力バッファをクリアします。
    PurgeComm(m_hSerial, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);

    // シリアルポートの通信条件を設定します。
    dcb.fBinary = TRUE;
    dcb.BaudRate = 9600;
    dcb.fParity = FALSE;
    dcb.Parity = NOPARITY;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.fOutxCtsFlow = FALSE; // TRUE;
    dcb.fOutxDsrFlow = FALSE;
    dcb.fDsrSensitivity = FALSE;
    dcb.fTXContinueOnXoff = FALSE;
    dcb.fOutX = FALSE;
    dcb.fInX = FALSE;
    dcb.fDtrControl = DTR_CONTROL_DISABLE; // DTR_CONTROL_ENABLE;
    dcb.fRtsControl = RTS_CONTROL_DISABLE; // RTS_CONTROL_HANDSHAKE;
    dcb.fNull = TRUE;

    // シリアル通信の設定を行います。
    if (!SetCommState(m_hSerial, &dcb))
    {
        // シリアル通信の設定でエラーの場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信のタイムアウトパラメータを取得します。
    COMMTIMEOUTS timeouts;
    ZeroMemory(&timeouts, sizeof(timeouts));
    if (!GetCommTimeouts(m_hSerial, &timeouts))
    {
        // シリアル通信のタイムアウトパラメータの取得でエラーの場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信のタイムアウトパラメータを再設定します。
    timeouts.ReadIntervalTimeout = MAXDWORD;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.ReadTotalTimeoutConstant = 0;  // さあどうだ
    timeouts.WriteTotalTimeoutMultiplier = 5;  // 5:adhoc value;
    timeouts.WriteTotalTimeoutConstant = 5;    // 5:adhoc value
    if (!SetCommTimeouts(m_hSerial, &timeouts))
    {
        // シリアル通信のタイムアウトパラメータの再設定でエラーの場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信の拡張機能を設定します。
    EscapeCommFunction(m_hSerial, SETRTS);

    // int writtenBytes = 0;
    // WriteFile(m_hSerial, "test1", 5, (LPDWORD)&writtenBytes, NULL);

    return TRUE;
}

/**
 * @brief シリアル通信の終了処理を行います。
 *
 * @return 処理結果 TRUE:成功/FALSE:失敗
 *         ※ここでは常に成功としています。
 */
BOOL CSIO::Finalize()
{
    // int writtenBytes = 0;
    // WriteFile(m_hSerial, "test2", 5, (LPDWORD)&writtenBytes, NULL);

    // シリアルのハンドルをクローズします。
    if (m_hSerial) {
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
    }

    return TRUE;
}


void CSIO::CheckPortSelection()
{
    if (PortSelectionChanged)
    {
        // int writtenBytes = 0;
        // WriteFile(m_hSerial, "test3", 5, (LPDWORD)&writtenBytes, NULL);

        PortSelectionChanged = FALSE;
        Finalize();
        Initialize();
    }
}



/**
 * @brief データを送信します。
 *
 * @param [in] sendData 送信するデータ
 * @return 処理結果 TRUE:成功/FALSE:失敗
 */
BOOL CSIO::Transmit(BYTE datum)
{
    DWORD dwErrors;
    COMSTAT ComStat;
    int writtenBytes = 0;
    char* buf = new char[2];
    buf[0] = (char)datum;
    buf[1] = '\0';

    ClearCommError(m_hSerial, &dwErrors, &ComStat);

    if (!WriteFile(m_hSerial, buf, 1, (LPDWORD)&writtenBytes, NULL))
    {
        // CStdioFile logfile;
        // logfile.Open(_T("log.txt"), CFile::modeCreate | CFile::modeWrite);
        // logfile.WriteString(_T("WriteFile failed"));
        // logfile.Close();
        return FALSE;
    }

    return TRUE;
}

/**
 * @brief 受信
 */
BOOL CSIO::Recieve()
{
    // 受信データを1バイト読み出します。
    BYTE datum;
    DWORD dwRead = 0;
    BOOL bRet = ReadFile(m_hSerial, (LPVOID)&datum, 1, &dwRead, NULL);

    // 受信データの読み出しでエラーの場合
    if (!bRet)
    {
        // エラーをクリアして、終了します。
        ULONG portError = 0;
        COMSTAT cs;
        ZeroMemory(&cs, sizeof(cs));
        ClearCommError(m_hSerial, &portError, &cs);

        return FALSE;
    }

    // 受信データがある場合
    if (dwRead > 0)
    {
        p_sbc6800->p_acia->Recieve(datum);
        // Transmit(datum);  // エコーバック
        return TRUE;
    }
    return FALSE;
}
