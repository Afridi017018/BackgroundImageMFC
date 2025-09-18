
// BGPngDlg.h : header file
//

#pragma once

#include <gdiplus.h>
#include <memory>


// CBGPngDlg dialog
class CBGPngDlg : public CDialogEx
{
// Construction
public:
	CBGPngDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_BGPNG_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

protected:
	// background image
	std::unique_ptr<Gdiplus::Image> m_bgImage;

	// draw background here
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	// make child text transparent so PNG shows through
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

private:
	Gdiplus::Image* LoadPngFromResource(UINT pngResId);
};
