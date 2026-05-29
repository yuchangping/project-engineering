// MFC_For_CUDADoc.cpp : implementation of the CMFC_For_CUDADoc class
//

#include "stdafx.h"
#include "MFC_For_CUDA.h"

#include "MFC_For_CUDADoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMFC_For_CUDADoc

IMPLEMENT_DYNCREATE(CMFC_For_CUDADoc, CDocument)

BEGIN_MESSAGE_MAP(CMFC_For_CUDADoc, CDocument)
END_MESSAGE_MAP()


// CMFC_For_CUDADoc construction/destruction

CMFC_For_CUDADoc::CMFC_For_CUDADoc()
{
	// TODO: add one-time construction code here

}

CMFC_For_CUDADoc::~CMFC_For_CUDADoc()
{
}

BOOL CMFC_For_CUDADoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}




// CMFC_For_CUDADoc serialization

void CMFC_For_CUDADoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}


// CMFC_For_CUDADoc diagnostics

#ifdef _DEBUG
void CMFC_For_CUDADoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CMFC_For_CUDADoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CMFC_For_CUDADoc commands
