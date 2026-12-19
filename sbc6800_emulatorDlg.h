
// sbc6800_emulatorDlg.h: 標頭檔
//

#pragma once
#include "sbc6800.h"

// Csbc6800emulatorDlg 對話方塊
class Csbc6800emulatorDlg : public CDialogEx
{
// 建構
public:
	Csbc6800emulatorDlg(CWnd* pParent = nullptr);	// 標準建構函式

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SBC6800_EMULATOR_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支援


// 程式碼實作
protected:
	HICON m_hIcon;

	// 產生的訊息對應函式
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnInitMenu(CMenu* pMenu);
	LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

public:
	CComboBox m_combo;

	afx_msg LRESULT OnCopyData(WPARAM wParam, LPARAM lParam);

// 値変数
private:
	CString m_sendData;
	CString m_recvData;

// 内部関数
private:
	BOOL StartSbcThread();
	static UINT CallExecuteSbc(LPVOID pParam);
	UINT ExecuteSbc();

// 内部変数
private:
	HANDLE m_hSerial;
	CWinThread* m_pSbcThread;
	BOOL m_bIsRecvThreadTerminated;
    CSBC6800* p_sbc6800;

public:
	afx_msg void OnClickedRadio1();
	afx_msg void OnClickedRadio2();
	afx_msg void OnBnClickedPort();
	afx_msg void OnBnClickedRomselect();
	afx_msg void OnBnClickedTrace();
//	BOOL trace;
	int trace;
#define TRACE_STOP  0
#define TRACE_WAIT  1
#define TRACE_RUN   2
	int m_TraceStats = TRACE_STOP;

	int m_TraceTimeCount = 0;
	int m_TraceStartAfter = 0;
	int m_TraceDuration = 0;

	void OnTimer(UINT_PTR nIDEvent);
	void ProcessTrace();

	CStatic m_Image;
	int m_portSelection;
    CString m_hexFile;
	int m_showTrace = 0;
    CString m_imageFile;
	void SetImage();
	void ReadSettings();
	void WriteSettings();
	afx_msg void OnOK();
	afx_msg void OnBnClickedOK();
	afx_msg void OnBnClickedCancel();
	CStatic m_tracelabel;
	CButton m_radio1;
	CButton m_radio2;
};
