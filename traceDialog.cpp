// listDialog.cpp: 實作檔案
//

#include "pch.h"
#include "sbc6800_emulator.h"
#include "traceDialog.h"
#include "afxdialogex.h"


// CListDialog 對話方塊

IMPLEMENT_DYNAMIC(CTraceDialog, CDialogEx)

CTraceDialog::CTraceDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG2, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
}

CTraceDialog::~CTraceDialog()
{
}

void CTraceDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_Edit_TraceStartAfter);
	DDX_Control(pDX, IDC_EDIT2, m_Edit_TraceDuration);
}


BEGIN_MESSAGE_MAP(CTraceDialog, CDialogEx)
	ON_BN_CLICKED(IDOK, &CTraceDialog::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT1, &CTraceDialog::OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, &CTraceDialog::OnEnChangeEdit2)
END_MESSAGE_MAP()


// CListDialog 訊息處理常式

BOOL CTraceDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	m_Edit_TraceStartAfter.SetWindowText(_T("10"));
	m_Edit_TraceDuration.SetWindowText(_T("10"));

	return TRUE;
}

void CTraceDialog::OnBnClickedOk()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	CDialogEx::OnOK();
	m_Edit_TraceStartAfter.GetWindowText(m_TraceStartAfter);
	m_Edit_TraceDuration.GetWindowText(m_TraceDuration);
}

void CTraceDialog::OnEnChangeEdit1()
{
	// TODO: これが RICHEDIT コントロールの場合、このコントロールが
	// この通知を送信するには、CDialogEx::OnInitDialog() 関数をオーバーライドし、
	// CRichEditCtrl().SetEventMask() を関数し呼び出します。
	// OR 状態の ENM_CHANGE フラグをマスクに入れて呼び出す必要があります。

	// TODO: ここにコントロール通知ハンドラー コードを追加してください。
}

void CTraceDialog::OnEnChangeEdit2()
{
	// TODO: これが RICHEDIT コントロールの場合、このコントロールが
	// この通知を送信するには、CDialogEx::OnInitDialog() 関数をオーバーライドし、
	// CRichEditCtrl().SetEventMask() を関数し呼び出します。
	// OR 状態の ENM_CHANGE フラグをマスクに入れて呼び出す必要があります。

	// TODO: ここにコントロール通知ハンドラー コードを追加してください。
}
