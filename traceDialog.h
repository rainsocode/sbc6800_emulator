#pragma once

class CTraceDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CTraceDialog)

public:
	CTraceDialog(CWnd* pParent = nullptr);   // 標準建構函式
	virtual ~CTraceDialog();

	BOOL OnInitDialog();

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG2 };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()

public:
	CEdit m_Edit_TraceStartAfter;
	CEdit m_Edit_TraceDuration;
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEdit1();
	afx_msg void OnEnChangeEdit2();
	CString m_TraceStartAfter;
	CString m_TraceDuration;
	afx_msg void OnStnClickedLabel();
};

