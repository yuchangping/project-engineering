
// stereo_3d_priDoc.h : interface of the Cstereo_3d_priDoc class
//


#pragma once
#include "MyLibOpenGL.h"

class Cstereo_3d_priDoc : public CDocument
{
protected: // create from serialization only
	Cstereo_3d_priDoc();
	DECLARE_DYNCREATE(Cstereo_3d_priDoc)

// Attributes
public:

// Operations
public:

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// Implementation
public:
	virtual ~Cstereo_3d_priDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Helper function that sets search content for a Search Handler
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
};
