#ifndef FRONTENDHEAP_HPP
#define FRONTENDHEAP_HPP

#include <gui_generated/common/FrontendHeapBase.hpp>

class FrontendHeap : public FrontendHeapBase
{
public:
    /* Types that the generated base class does not know about can be added to these lists. */
    typedef GeneratedViewTypes CombinedViewTypes;
    typedef GeneratedPresenterTypes CombinedPresenterTypes;
    typedef GeneratedTransitionTypes CombinedTransitionTypes;

    typedef touchgfx::meta::select_type_maxsize<CombinedViewTypes>::type MaxViewType;
    typedef touchgfx::meta::select_type_maxsize<CombinedPresenterTypes>::type MaxPresenterType;
    typedef touchgfx::meta::select_type_maxsize<CombinedTransitionTypes>::type MaxTransitionType;

    static FrontendHeap& getInstance()
    {
        static FrontendHeap instance;
        return instance;
    }

    touchgfx::Partition<CombinedPresenterTypes, 1> presenters;
    touchgfx::Partition<CombinedViewTypes, 1> views;
    touchgfx::Partition<CombinedTransitionTypes, 1> transitions;
    FrontendApplication app;
    Model model;

private:
    FrontendHeap()
        : FrontendHeapBase(presenters, views, transitions, app),
          app(model, *this)
    {
        gotoStartScreen(app);
    }
};

#endif // FRONTENDHEAP_HPP
