// listDialog.cpp: 實作檔案
//

#include "pch.h"
#include "sbc6800_emulator.h"
#include "listDialog.h"
#include "afxdialogex.h"


// CListDialog 對話方塊

IMPLEMENT_DYNAMIC(CListDialog, CDialogEx)

CListDialog::CListDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
}

CListDialog::~CListDialog()
{
}

void CListDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LABEL, m_label);
	DDX_Control(pDX, IDC_LIST1, m_list);
}


BEGIN_MESSAGE_MAP(CListDialog, CDialogEx)
	ON_BN_CLICKED(IDOK, &CListDialog::OnBnClickedOk)
END_MESSAGE_MAP()


// CListDialog 訊息處理常式

BOOL CListDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	if (m_target == TARGETPORT) {
		m_label.SetWindowText(_T("Port"));
		m_list.AddString(_T("COM1"));
		m_list.AddString(_T("COM2"));
		m_list.AddString(_T("COM3"));
		m_list.AddString(_T("COM4"));
		m_list.AddString(_T("COM5"));
		m_list.AddString(_T("COM6"));
		m_list.AddString(_T("COM7"));
		m_list.AddString(_T("COM8"));
		m_list.AddString(_T("COM9"));
	}

	if (m_target == TARGETROM) {
		m_label.SetWindowTextW(_T("ROM"));
		m_list.AddString(_T("680B Monitor & VTL"));
		m_list.AddString(_T("TESTPOL"));
		m_list.AddString(_T("TESTINT"));
		m_list.AddString(_T("MikBUG 1F"));
		m_list.AddString(_T("MikBUG 7F"));
		m_list.AddString(_T("Universal Monitor"));
		m_list.AddString(_T("VTL Standalone"));
	}

	m_list.SetCurSel(m_selection);
	m_set = FALSE;

	return TRUE;
}


void CListDialog::SetTarget(int target)
{
	m_target = target;
}


void CListDialog::OnBnClickedOk()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	CDialogEx::OnOK();
	m_set = TRUE;
	m_selection = m_list.GetCurSel();
}

