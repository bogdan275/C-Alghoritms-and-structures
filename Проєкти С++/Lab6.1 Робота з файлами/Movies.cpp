#include "pch.h"
#include "Movies.h"
#if __has_include("Movies.g.cpp")
#include "Movies.g.cpp"
#endif

using namespace winrt;
using namespace Windows::UI::Xaml;

namespace winrt::Lab61::implementation
{
    int32_t Movies::MyProperty()
    {
        throw hresult_not_implemented();
    }

    void Movies::MyProperty(int32_t /* value */)
    {
        throw hresult_not_implemented();
    }

    void Movies::ClickHandler(IInspectable const&, RoutedEventArgs const&)
    {
        Button().Content(box_value(L"Clicked"));
    }
}
