
// AIVEX_TESTDlg.h: 헤더 파일
//

#pragma once


// CAIVEXTESTDlg 대화 상자
class CAIVEXTESTDlg : public CDialogEx
{
// 생성입니다.
public:
	CAIVEXTESTDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_AIVEX_TEST_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonLoad();
	afx_msg void OnBnClickedButtonBlur();
	afx_msg void OnBnClickedButtonSave();
	afx_msg void OnBnClickedButtonImagePath();
	CEdit m_editImagePath;
	CStatic m_image1;
	CStatic m_image2;

	bool GetImageFilesInFolder(const std::string& folder, std::vector<std::string>& files);
	CStatic m_textImagepath;
	CStatic m_textResultPath;
	CStatic m_textKernelSize;

};
