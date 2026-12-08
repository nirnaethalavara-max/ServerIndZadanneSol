#pragma once
#include "IFN_07.h" 

extern long g_lObjs;
extern long g_lLocks;

class CIFN_07 : public IFN_07, public IVer
{
protected:

    // Reference count 
    long m_lRef;

public:

    CIFN_07();
    ~CIFN_07();

public:

    STDMETHOD(QueryInterface(REFIID, void**));
    STDMETHOD_(ULONG, AddRef());
    STDMETHOD_(ULONG, Release());

    STDMETHOD(Fun71)(int a, int b, float* res);
    STDMETHOD(Fun72)(int a, int b, double* res);
    STDMETHOD(Fun73)(double in, double* out);

    STDMETHOD(GetAuthor)(wchar_t* name, wchar_t** author);
};

class MathClassFactory : public IClassFactory 
{
protected: 

    long m_lRef; 

public: 

    MathClassFactory();
    ~MathClassFactory();

// IUnknown 
STDMETHOD( QueryInterface(REFIID, void** )); 
STDMETHOD_(ULONG, AddRef()); 
STDMETHOD_(ULONG, Release()); 

// IClassFactory 
STDMETHOD( CreateInstance(LPUNKNOWN, REFIID, void**)); 
STDMETHOD( LockServer(BOOL));
};