
// BGPngDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "BGPng.h"
#include "BGPngDlg.h"
#include "afxdialogex.h"
#include "Resource.h"

#include <gdiplus.h>
#include <ObjIdl.h>   // IStream, CreateStreamOnHGlobal
using namespace Gdiplus;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CBGPngDlg dialog



CBGPngDlg::CBGPngDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_BGPNG_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CBGPngDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CBGPngDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()

	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CBGPngDlg message handlers

BOOL CBGPngDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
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
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	// Load PNG from resource (IDB_PNG1 from Resource.h / .rc)
	m_bgImage.reset(LoadPngFromResource(IDB_PNG1));


	return TRUE;  // return TRUE  unless you set the focus to a control
}








// Helper to wrap a PNG resource into a GDI+ Image
Gdiplus::Image* CBGPngDlg::LoadPngFromResource(UINT pngResId)
{
	// Find the PNG resource
	HRSRC hRsrc = ::FindResource(AfxGetResourceHandle(),
		MAKEINTRESOURCE(pngResId),
		L"PNG");
	if (!hRsrc) return nullptr;

	DWORD imageSize = ::SizeofResource(AfxGetResourceHandle(), hRsrc);
	if (imageSize == 0) return nullptr;

	HGLOBAL hResData = ::LoadResource(AfxGetResourceHandle(), hRsrc);
	if (!hResData) return nullptr;

	void* pResData = ::LockResource(hResData);
	if (!pResData) return nullptr;

	// Copy resource data to a movable global buffer
	HGLOBAL hBuffer = ::GlobalAlloc(GMEM_MOVEABLE, imageSize);
	if (!hBuffer) return nullptr;

	void* pBuffer = ::GlobalLock(hBuffer);
	if (!pBuffer) { ::GlobalFree(hBuffer); return nullptr; }

	memcpy(pBuffer, pResData, imageSize);
	::GlobalUnlock(hBuffer);

	// Create IStream* on the HGLOBAL; set fDeleteOnRelease=TRUE so it frees memory for us
	IStream* pStream = nullptr;
	if (FAILED(::CreateStreamOnHGlobal(hBuffer, TRUE, &pStream)))
	{
		::GlobalFree(hBuffer);
		return nullptr;
	}

	// GDI+ can load Image directly from a stream (PNG decoder)
	Image* pImg = Image::FromStream(pStream, FALSE);
	pStream->Release();

	// Validate
	if (!pImg || pImg->GetLastStatus() != Ok)
	{
		delete pImg;
		return nullptr;
	}
	return pImg; // caller takes ownership (we wrap it in unique_ptr)
}

// Paint the background with the PNG (scaled to the dialog size)
BOOL CBGPngDlg::OnEraseBkgnd(CDC* pDC)
{
	if (m_bgImage && m_bgImage->GetLastStatus() == Ok)
	{
		CRect rc;
		GetClientRect(&rc);

		Graphics g(pDC->GetSafeHdc());
		g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
		g.SetPixelOffsetMode(PixelOffsetModeHighQuality);

		// Option 1: Stretch to fill dialog client area
		g.DrawImage(m_bgImage.get(),
			Rect(rc.left, rc.top, rc.Width(), rc.Height()));

		// If you prefer to keep aspect ratio, you can compute a fitted rect instead.

		return TRUE; // we handled the background
	}

	// Fallback: default erase
	return CDialogEx::OnEraseBkgnd(pDC);
}

// Make static text backgrounds transparent so the PNG shows through
HBRUSH CBGPngDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_STATIC)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)::GetStockObject(NULL_BRUSH);
	}
	// For edit/checkbox/etc., you can also set transparent if you want
	return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}









void CBGPngDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CBGPngDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CBGPngDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

