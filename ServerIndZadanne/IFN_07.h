#pragma once
#include<Windows.h>

// {3F360724-B64A-429B-9353-A2FEDC309B2B}
DEFINE_GUID(CLSID_ÑIFN_07,
    0x3f360724, 0xb64a, 0x429b, 0x93, 0x53, 0xa2, 0xfe, 0xdc, 0x30, 0x9b, 0x2b);

// {F2F3A0D5-57BB-4A9B-977E-D1ACAA9E92DD}
DEFINE_GUID(IID_IFN_07,
    0xf2f3a0d5, 0x57bb, 0x4a9b, 0x97, 0x7e, 0xd1, 0xac, 0xaa, 0x9e, 0x92, 0xdd);

// {CCF05862-46B0-4551-AA53-7315FDF3A29F}
DEFINE_GUID(IID_IVer,
    0xccf05862, 0x46b0, 0x4551, 0xaa, 0x53, 0x73, 0x15, 0xfd, 0xf3, 0xa2, 0x9f);


class IFN_07 : public IUnknown
{
public:
    STDMETHOD(Fun71(int a, int b, float* res)) PURE;
    STDMETHOD(Fun72(int a, int b, double* res)) PURE;
    STDMETHOD(Fun73(double in, double* out)) PURE;
};

class IVer : public IUnknown
{
public:
    STDMETHOD(GetAuthor(wchar_t* name, wchar_t** author)) PURE;    
};