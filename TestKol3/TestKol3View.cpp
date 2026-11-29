
// TestKol3View.cpp : implementation of the CTestKol3View class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "TestKol3.h"
#endif

#include "TestKol3Doc.h"
#include "TestKol3View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTestKol3View

IMPLEMENT_DYNCREATE(CTestKol3View, CView)

BEGIN_MESSAGE_MAP(CTestKol3View, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

// CTestKol3View construction/destruction

CTestKol3View::CTestKol3View() noexcept
{
	bg = new DImage();
	glava = new DImage();
	saka = new DImage();
	telo = new DImage();
	stopalo = new DImage();
	nadlaktica = new DImage();
	podlaktica = new DImage();
	podkolenica = new DImage();
	nadkolenica = new DImage();
	// TODO: add construction code here
	bg->Load(_T("pozadina.jpg"));
	glava->Load(_T("glava.png"));
	nadkolenica->Load(_T("nadkolenica.png"));
	podkolenica->Load(_T("podkolenica.png"));
	nadlaktica->Load(_T("nadlaktica.png"));
	podlaktica->Load(_T("podlaktica.png"));
	saka->Load(_T("saka.png"));
	stopalo->Load(_T("stopalo.png"));
	telo->Load(_T("telo.png"));
	rotRobot=rotNadlaktica=rotPodlaktica=rotSaka=0.0f;
	scaleRobot = 1.0f;
}

CTestKol3View::~CTestKol3View()
{
	delete bg;
	delete glava;
	delete saka;
	delete stopalo;
	delete telo;
	delete nadlaktica;
	delete podlaktica;
	delete nadkolenica;
	delete podkolenica;
}

BOOL CTestKol3View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

void CTestKol3View::DrawBackground(CDC* pDC)
{
	CRect rect(0, 0, bg->Width(),bg->Height());
	bg->Draw(pDC, rect, rect);
}

void CTestKol3View::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM state = { 1,0,0,1,dX,dY };
	if (rightMultiply)
		pDC->ModifyWorldTransform(&state, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&state, MWT_LEFTMULTIPLY);
}

void CTestKol3View::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	float rad = angle * 3.14159f / 180;
	XFORM state = { cos(rad),sin(rad),-sin(rad),cos(rad),0,0};
	if (rightMultiply)
		pDC->ModifyWorldTransform(&state, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&state, MWT_LEFTMULTIPLY);
}

void CTestKol3View::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM state = { sX,0,0,sY,0,0 };
	if (rightMultiply)
		pDC->ModifyWorldTransform(&state, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&state, MWT_LEFTMULTIPLY);
}

void CTestKol3View::DrawImgTransparent(CDC* pDC, DImage* pImage)
{
	if (!pDC || !pImage || !pImage->isValid())
		return;

	CBitmap* pBmp = pImage->GetBitmap();//bitmapa koju crtamo
	if (!pBmp)
		return;

	int w = pImage->Width();
	int h = pImage->Height();

	CDC srcDC, maskDC;//dva dodatna DC-a
	srcDC.CreateCompatibleDC(pDC);
	maskDC.CreateCompatibleDC(pDC);
	CBitmap* pOldSrcBmp = srcDC.SelectObject(pBmp);
	// 1. Jednobitna maska: pozadina (boja s (0,0)) -> belo (1), lik -> crno (0)
	CBitmap maskBmp;
	maskBmp.CreateBitmap(w, h, 1, 1, NULL);
	CBitmap* pOldMaskBmp = maskDC.SelectObject(&maskBmp);//bitmapa za maskDC
	COLORREF clrBg = srcDC.GetPixel(0, 0);
	COLORREF oldBk = srcDC.SetBkColor(clrBg);
	maskDC.BitBlt(0, 0, w, h, &srcDC, 0, 0, SRCCOPY);//SRCCOPY ono sto je SA BkColor je 1 ostalo je 0
	// 2. U izvornoj slici pozadinu uèini crnom, a lik zadrži u boji
	COLORREF oldTxt = srcDC.SetTextColor(RGB(255, 255, 255));//ovo je bela za masku
	srcDC.SetBkColor(RGB(0, 0, 0));//crna pozadina cron sa maske
	srcDC.BitBlt(0, 0, w, h, &maskDC, 0, 0, SRCAND);//pozadina and 0 je nista a ostatak and 1 ostaje isto
	// 3. Prvo izreži rupu u pozadini scene (SRCAND), zatim upiši lik (SRCPAINT)
	pDC->BitBlt(0, 0, w, h, &maskDC, 0, 0, SRCAND);//maska reze rupu jer je to samo pozadina koja je gde je ono sto crtamo su 0 znaci rupa
	pDC->BitBlt(0, 0, w, h, &srcDC, 0, 0, SRCPAINT);//sad radimo OR sa SRCPAINT rupa sa 0 ili slika je slika, a
	//1 ili transparentna pozadina je transparentna pozadina
	// Vrati izvorne postavke i bitmape
	srcDC.SetTextColor(oldTxt);
	srcDC.SetBkColor(oldBk);
	maskDC.SelectObject(pOldMaskBmp);
	srcDC.SelectObject(pOldSrcBmp);
}

void CTestKol3View::DrawHead(CDC* pDC)
{
	DrawImgTransparent(pDC, glava);
}

void CTestKol3View::DrawHalf(CDC* pDC)
{
	XFORM initialState;
	pDC->GetWorldTransform(&initialState);
	DrawImgTransparent(pDC, telo);
	XFORM ruka;
	pDC->GetWorldTransform(&ruka);
	Translate(pDC, -10, 30, false);//ovo je bitna translacija kaze telo (25,65), nadlaktica (35,35) translate je po x 25-35=1-10, a po y 65-35=30
	//ovo je podesavanje centra rotacije da bolje izgleda
	Translate(pDC, 31, 28, false);
	Rotate(pDC, rotNadlaktica, false);
	Translate(pDC, -31, -28, false);
	DrawImgTransparent(pDC, nadlaktica);
	Translate(pDC, -10, 134, false);//ova je malo menjana
	Translate(pDC, 26, 38, false);
	Rotate(pDC, -rotPodlaktica, false);
	Translate(pDC, -26, -38, false);
	DrawImgTransparent(pDC, podlaktica);
	Translate(pDC, 5, 137, false);
	Translate(pDC, 24, 8, false);
	Rotate(pDC, rotSaka, false);
	Translate(pDC, -24, -8, false);
	DrawImgTransparent(pDC, saka);
	pDC->SetWorldTransform(&ruka);
	Translate(pDC, 32, 242, false);
	DrawImgTransparent(pDC, nadkolenica);
	Translate(pDC, 5, 147, false);
	DrawImgTransparent(pDC, podkolenica);
	Translate(pDC, 5, 232, false);
	DrawImgTransparent(pDC, stopalo);
	pDC->SetWorldTransform(&initialState);

}

void CTestKol3View::DrawRobot(CDC* pDC)//napomena sve je otezano jer je moja implementacija draw transparent ne njihova
{
	XFORM startState,center;
	pDC->GetWorldTransform(&startState);
	int cx=bg->Width()/2, cy=bg->Height()/2;
	Translate(pDC, cx, cy, false);
	Scale(pDC, scaleRobot, scaleRobot, false);
	Rotate(pDC, rotRobot, false);
	pDC->GetWorldTransform(&center);//centra svega
	Translate(pDC, -45, -445, false);
	DrawHead(pDC);
	Translate(pDC, -57, 105, false);
	DrawHalf(pDC);
	Translate(pDC, 210, 0, false);
	Scale(pDC, -1.0, 1.0, false);
	DrawHalf(pDC);
	pDC->SetWorldTransform(&startState);
}

// CTestKol3View drawing

void CTestKol3View::OnDraw(CDC* pDC)
{
	CTestKol3Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	CDC memDC;
	CRect rect;
	GetClientRect(&rect);
	memDC.CreateCompatibleDC(pDC);
	CBitmap bmp;//bitmapa po kojoj crtamo
	bmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&bmp);//selektujemo je
	int graphicsMode = memDC.SetGraphicsMode(GM_ADVANCED);
	DrawBackground(&memDC);
	DrawRobot(&memDC);
	BitBlt(*pDC, 0, 0, rect.Width(), rect.Height(), memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();
	bmp.DeleteObject();
}


// CTestKol3View printing

BOOL CTestKol3View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CTestKol3View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CTestKol3View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CTestKol3View diagnostics

#ifdef _DEBUG
void CTestKol3View::AssertValid() const
{
	CView::AssertValid();
}

void CTestKol3View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTestKol3Doc* CTestKol3View::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTestKol3Doc)));
	return (CTestKol3Doc*)m_pDocument;
}
#endif //_DEBUG


// CTestKol3View message handlers

void CTestKol3View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	switch (nChar) {
	case '1': {
		rotRobot += 10.0f;
		scaleRobot = max(0.2f, scaleRobot * 0.9f); // rotira se i smanjuje
		Invalidate();
	}break;
	case '2': {
		rotRobot -= 10.0f;
		scaleRobot = min(2.5f, scaleRobot * 1.1f); // rotira se u suprotno i poveæava
		Invalidate();
	}break;
	case 'A': {
		if (rotSaka < 30.0f)rotSaka += 2.0f;
		Invalidate();
	}break;
	case 'S': {
		if (rotSaka > -10.0f)rotSaka -= 2.0f;
		Invalidate();
	}break;
	case 'D': {
		if (rotPodlaktica < 80.0f)rotPodlaktica += 2.0f;
		Invalidate();
	}break;
	case 'F': {
		if (rotPodlaktica > -10.0f)rotPodlaktica -= 2.0f;
		Invalidate();
	}break;
	case 'G': {
		if (rotNadlaktica < 90.0f)rotNadlaktica += 2.0f;
		Invalidate();
	}break;
	case 'H': {
		if (rotNadlaktica > -10.0f)rotNadlaktica -= 2.0f;
		Invalidate();
	}break;
	default:break;
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CTestKol3View::OnEraseBkgnd(CDC* pDC)
{
	return true;
}
