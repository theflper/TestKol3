
// TestKol3View.h : interface of the CTestKol3View class
//

#pragma once
#include "DImage.h"

class CTestKol3View : public CView
{
protected: // create from serialization only
	CTestKol3View() noexcept;
	DECLARE_DYNCREATE(CTestKol3View)
	DImage* glava;
	DImage* bg;
	DImage* podlaktica;
	DImage* nadlaktica;
	DImage* podkolenica;
	DImage* nadkolenica;
	DImage* saka;
	DImage* stopalo;
	DImage* telo;
	float rotRobot,rotNadlaktica,rotPodlaktica,rotSaka,scaleRobot;
// Attributes
public:
	CTestKol3Doc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	void DrawBackground(CDC* pDC);
	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void DrawImgTransparent(CDC* pDC, DImage* pImage);
	void DrawHead(CDC* pDC);
	void DrawHalf(CDC* pDC);
	void DrawRobot(CDC* pDC);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CTestKol3View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};

#ifndef _DEBUG  // debug version in TestKol3View.cpp
inline CTestKol3Doc* CTestKol3View::GetDocument() const
   { return reinterpret_cast<CTestKol3Doc*>(m_pDocument); }
#endif

