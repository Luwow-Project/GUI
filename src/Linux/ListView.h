#pragma once

#include "IGuiModule.h"

#include <gtkmm/scrolledwindow.h>
#include <gtkmm/treestore.h>
#include <gtkmm/treeview.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class Window;

// A tree view in a scrolled window, which shows a list as a tree without expanders
class ListView : public IListView {
public:
    ListView(const ListViewDescriptor& descriptor, IControl* parent);
    ~ListView() override;
    void* getNativeHandle() const override { return treeView->gobj(); }

    void setItems(const std::vector<ListItem>& items) override;
    void setSelected(const std::vector<int>& path) override;
    std::vector<int> getSelected() const override;
    void setBounds(int left, int top, int width, int height) override;

private:
    struct Columns : Gtk::TreeModelColumnRecord {
        Gtk::TreeModelColumn<Glib::ustring> text;
        Columns() { add(text); }
    };

    void insertItems(const std::vector<ListItem>& items, const Gtk::TreeIter* parent);

    Window* window = nullptr;
    Columns columns;
    Glib::RefPtr<Gtk::TreeStore> store;
    Gtk::TreeView* treeView = nullptr;
    Gtk::ScrolledWindow* scrolled = nullptr;
    sigc::connection changed;
    bool updating = false;
};

} // namespace Luwow::Gui
