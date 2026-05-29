// MFC_For_CUDADoc.h : interface of the CMFC_For_CUDADoc class
//


#pragma once


class CMFC_For_CUDADoc : public CDocument
{
protected: // create from serialization only
	CMFC_For_CUDADoc();
	DECLARE_DYNCREATE(CMFC_For_CUDADoc)

// Attributes
public:

// Operations
public:

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CMFC_For_CUDADoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};


