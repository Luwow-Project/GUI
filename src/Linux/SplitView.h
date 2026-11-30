#pragma once

#include "IGuiModule.h"

#include <gtkmm/paned.h>
#include <sigc++/connection.h>
#include <vector>

namespace Luwow::Gui {

class Window;

// GTK's paned, with its panels in order as its first and second child
class SplitView : public ISplitView {
public:
    SplitView(const SplitViewDescriptor& descriptor, IControl* parent);
    ~SplitView() override;
    void* getNativeHandle() const override { return paned->gobj(); }

    void setVertical(bool vertical) override;
    void setPosition(int position) override;
    void setMinimums(int first, int second) override;
    int getPosition() const override;
    void setBounds(int left, int top, int width, int height) override;
    void insertPane(size_t index, IPanel* pane) override;
    void removePane(IPanel* pane) override;

    Window* getWindow() const { return window; }

private:
    // Puts the panels in as the paned's children, in order
    void arrange();
    // Gives the panels their minimums as their size requests
    void requestMinimums();
    // The position kept within the panels' minimums
    int clamped(int position) const;

    Window* window = nullptr;
    Gtk::Paned* paned = nullptr;
    std::vector<IPanel*> panes;
    sigc::connection moved;
    int minimumFirst = 0;
    int minimumSecond = 0;
};

} // namespace Luwow::Gui
