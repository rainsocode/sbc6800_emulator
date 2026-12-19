
// sbc6800_emulatorDlg.cpp: 實作檔案
//

#pragma once
#include "pch.h"
#include "framework.h"
#include "sbc6800_emulator.h"
#include "sbc6800_emulatorDlg.h"
#include "afxdialogex.h"
#include "listDialog.h"
#include "traceDialog.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 對 App About 使用 CAboutDlg 對話方塊

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();
	BOOL OnInitDialog();

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

// 程式碼實作
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

BOOL CAboutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	return TRUE;
}


// Csbc6800emulatorDlg 對話方塊

Csbc6800emulatorDlg::Csbc6800emulatorDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SBC6800_EMULATOR_DIALOG, pParent)
	// , trace(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
}

void Csbc6800emulatorDlg::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, IDC_IMAGE, m_Image);
}

BEGIN_MESSAGE_MAP(Csbc6800emulatorDlg, CDialogEx)
	ON_WM_TIMER()
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_INITMENU()		// メニューの描画のテスト void Csbc6800emulatorDlg::OnInitMenu(CMenu* pMenu) も参照
END_MESSAGE_MAP()


// Csbc6800emulatorDlg 訊息處理常式

BOOL Csbc6800emulatorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 將 [關於...] 功能表加入系統功能表。

	ReadSettings();

	// IDM_ABOUTBOX 必須在系統命令範圍之中。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_PORT, _T("Port"));
			pSysMenu->AppendMenu(MF_STRING, IDM_ROM, _T("ROM"));
			if (m_showTrace)  // トレースは普段は使わない機能なので隠しておく
			{
				pSysMenu->AppendMenu(MF_STRING, IDM_TRACE, _T("Trace"));
			}
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 設定此對話方塊的圖示。當應用程式的主視窗不是對話方塊時，
	// 框架會自動從事此作業
	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	// TODO: 在此加入額外的初始設定
    StartSbcThread();    // SBC6800実行スレッドを開始します。
	Sleep(20);  // SBC6800実行スレッドが動き出すまで少し待ちます。

	SetTimer(1, 1000, NULL);
	// 1000ミリ秒毎にタイマー割込み -> OnTimer()で処理
	// Edgeでcdialog ポーリングで検索したらCopilotが教えてくれた

	return TRUE;  // 傳回 TRUE，除非您對控制項設定焦點
}

void Csbc6800emulatorDlg::SetImage()
{
	RECT rect2;
	CDC* cdc;
	int iWidth, iHeight;

	cdc = m_Image.GetDC();
	m_Image.GetWindowRect(&rect2);
	iWidth = rect2.right - rect2.left;
	iHeight = rect2.bottom - rect2.top;

	CString cs = _T(" not found");
	cs = m_imageFile + cs;

	CImage img;
	HRESULT ret = img.Load(m_imageFile);
	if (img.IsNull()) {
		AfxMessageBox(cs, MB_ICONERROR);
		return;
	}

	//StretchBltで描画領域に合わせてリサイズ
	CDC bmpDC;
	CBitmap* cbmp;
	cbmp = CBitmap::FromHandle(img);
	bmpDC.CreateCompatibleDC(cdc);
	CBitmap* oldbmp = bmpDC.SelectObject(cbmp);
	//伸縮すると画像が汚くなるので伸縮モードを指定
    //詳細はMSDN参照
	cdc->SetStretchBltMode(STRETCH_HALFTONE);
	//ブラシのずれを防止するためSetBrushOrgExを呼び出す
	cdc->SetBrushOrg(0, 0);
	//画像を伸縮してピクチャーボックスに表示
	//詳細はMSDN参照
	cdc->StretchBlt(0, 0, iWidth, iHeight, &bmpDC, 0, 0, img.GetWidth(), img.GetHeight(), SRCCOPY);
	bmpDC.SelectObject(oldbmp);

	//後片付け
	cbmp->DeleteObject();
	bmpDC.DeleteDC();
	ReleaseDC(cdc);
}

void Csbc6800emulatorDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		ProcessTrace();
	}
	CDialogEx::OnTimer(nIDEvent);
}

void Csbc6800emulatorDlg::ProcessTrace()
{
	m_TraceTimeCount++;
	if (m_TraceStats == TRACE_WAIT && m_TraceStartAfter <= m_TraceTimeCount)
	{
		MessageBeep(MB_OK);
		m_TraceStats = TRACE_RUN;
		p_sbc6800->TraceOn();
	}
	if (m_TraceStats == TRACE_RUN && m_TraceDuration <= m_TraceTimeCount - m_TraceStartAfter)
	{
		MessageBeep(MB_OK);
		m_TraceStats = TRACE_STOP;
		p_sbc6800->TraceOff();
	}
}

void Csbc6800emulatorDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_PORT)
	{
		OnBnClickedPort();
	}
	else if ((nID & 0xFFF0) == IDM_ROM)
	{
		OnBnClickedRomselect();
	}
	else if ((nID & 0xFFF0) == IDM_TRACE)
	{
		OnBnClickedTrace();
	}
	else if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}

	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果將最小化按鈕加入您的對話方塊，您需要下列的程式碼，
// 以便繪製圖示。對於使用文件/檢視模式的 MFC 應用程式，
// 框架會自動完成此作業。

void Csbc6800emulatorDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 繪製的裝置內容

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 將圖示置中於用戶端矩形
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 描繪圖示
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
		SetImage();
	}
}

// 當使用者拖曳最小化視窗時，
// 系統呼叫這個功能取得游標顯示。
HCURSOR Csbc6800emulatorDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


LRESULT Csbc6800emulatorDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	// クローズメッセージの場合
	if (message == WM_CLOSE)
	{
		p_sbc6800->Continue = FALSE;
		Sleep(20);  // wait for SBC6800 THread ends
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}


// SBC6800実行スレッドを開始します。
BOOL Csbc6800emulatorDlg::StartSbcThread()
{
    // スレッドを生成します。
    m_pSbcThread = AfxBeginThread(CallExecuteSbc, (LPVOID)this, THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED, NULL);

    // スレッドが生成できない場合
    if (!m_pSbcThread)
    {
        // エラーで終了します。
        return FALSE;
    }

    // スレッドを開始します。
    m_pSbcThread->m_pMainWnd = this;
    m_pSbcThread->m_bAutoDelete = TRUE;
    m_pSbcThread->ResumeThread();
    return TRUE;
}

UINT Csbc6800emulatorDlg::CallExecuteSbc(LPVOID pParam)
{
	Csbc6800emulatorDlg* pSwtpc6800emulatorDlg = dynamic_cast<Csbc6800emulatorDlg*>(reinterpret_cast<CWnd*>(pParam));
	if (pSwtpc6800emulatorDlg)
	{
		pSwtpc6800emulatorDlg->ExecuteSbc();
	}
	return 0;
}

// SBC6800スレッド本体
UINT Csbc6800emulatorDlg::ExecuteSbc()
{
	p_sbc6800 = new CSBC6800();
	p_sbc6800->Assembly();
	p_sbc6800->SetPortSelection(m_portSelection);
	p_sbc6800->SetHexFile(m_hexFile);
    p_sbc6800->Execute();
	delete p_sbc6800;
    return 0;
}


void Csbc6800emulatorDlg::OnClickedRadio1()  // trace on button
{
	// sbc6800.TraceOn();
}


void Csbc6800emulatorDlg::OnClickedRadio2()  // trace off button
{

}

void Csbc6800emulatorDlg::OnBnClickedPort()
{
	CListDialog dlg;
	dlg.SetTarget(TARGETPORT);
	dlg.m_selection = m_portSelection;
	dlg.DoModal();
	if (dlg.m_set)
	{
		m_portSelection = dlg.m_selection;
		p_sbc6800->SetPortSelection(m_portSelection);
		WriteSettings();
	}
}

void Csbc6800emulatorDlg::OnBnClickedTrace()
{
	CTraceDialog dlg;

	if (dlg.DoModal() == IDOK)
	{
		m_TraceStats = TRACE_WAIT;
		m_TraceStartAfter = _ttoi(dlg.m_TraceStartAfter);
		if (100 < m_TraceStartAfter)  m_TraceStartAfter = 100;
		if (m_TraceStartAfter < 0)  m_TraceStartAfter = 0;
		m_TraceDuration = _ttoi(dlg.m_TraceDuration);
		if (100 < m_TraceDuration)  m_TraceDuration = 100;
		if (m_TraceDuration < 0)  m_TraceDuration = 0;
		m_TraceTimeCount = 0;
		// p_sbc6800->TraceOn();
	}
}


void Csbc6800emulatorDlg::OnBnClickedRomselect()
{
	CFileDialog	FDlg(TRUE, _T("HEX"), m_hexFile, OFN_FILEMUSTEXIST, _T("HEX Files(*.HEX)|*.HEX|All Files(*.*)|*.*||"));

	// OKが押されたらファイルを開く
	if (FDlg.DoModal() == IDOK) 
	{
		m_hexFile = FDlg.GetPathName();
        p_sbc6800->SetHexFile(m_hexFile);
		WriteSettings();
	}
}


void Csbc6800emulatorDlg::ReadSettings()
{
	CStdioFile infile;
	BOOL result;
	CString oneline;

	m_portSelection = 0;
	m_hexFile = _T("");
	m_showTrace = 0;
	m_imageFile = _T("sbc6800.bmp");

	result = infile.Open(_T("settings.txt"), CFile::modeRead);
	if (!result)
	{
		return;
	}

	while (infile.ReadString(oneline))
	{
		if (oneline.Left(4) == CString("Port"))
		{
			m_portSelection = _ttoi(oneline.Mid(5)) -1;
		}
		if (oneline.Left(7) == CString("HexFile"))
		{
			m_hexFile = oneline.Mid(8);
		}
		if (oneline.Left(9) == CString("ShowTrace"))
		{
			m_showTrace = _ttoi(oneline.Mid(10));
		}
		if (oneline.Left(9) == CString("ImageFile"))
		{
			m_imageFile = oneline.Mid(10);
		}
	}

	infile.Close();
}


void Csbc6800emulatorDlg::WriteSettings()
{
	CStdioFile outfile;
	int result;
	CString oneline;

	result = outfile.Open(_T("settings.txt"), CFile::modeCreate | CFile::modeWrite | CFile::typeText);

	if (!result)
	{
		return;
	}

	oneline.Format(_T("Port %1u\n"), m_portSelection +1);
	outfile.WriteString(oneline);
    outfile.WriteString(_T("HexFile "));
    outfile.WriteString(m_hexFile);
	outfile.WriteString(_T("\n"));
	oneline.Format(_T("ShowTrace %1u\n"), m_showTrace);
	outfile.WriteString(oneline);
    outfile.WriteString(_T("ImageFile "));
    outfile.WriteString(m_imageFile);
	outfile.WriteString(_T("\n"));

	outfile.Close();
}

void Csbc6800emulatorDlg::OnBnClickedOK()
{

}

void Csbc6800emulatorDlg::OnBnClickedCancel()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	CDialogEx::OnCancel();
	p_sbc6800->Continue = FALSE;
	Sleep(20);  // wait for SBC6800 thread ends
}

void Csbc6800emulatorDlg::OnOK()
{

}

void Csbc6800emulatorDlg::OnInitMenu(CMenu* pMenu)		// メニューの描画のテスト ON_WM_INITMENU() も参照
{
	CDialogEx::OnInitMenu(pMenu);
	DrawMenuBar();
}


