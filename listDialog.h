#pragma once


// listDialog 對話方塊

#define TARGETPORT 1
#define TARGETROM  2

class CListDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CListDialog)

public:
	CListDialog(CWnd* pParent = nullptr);   // 標準建構函式
	virtual ~CListDialog();

	BOOL OnInitDialog();
	void SetTarget(int target);

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()

public:
	CStatic m_label;
	int m_target;
	CListBox m_list;
	int m_selection;
	afx_msg void OnBnClickedOk();
	BOOL m_set;
};

