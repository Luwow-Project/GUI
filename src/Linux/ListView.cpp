#include "ListView.h"
#include "Window.h"

#include <stdexcept>

namespace Luwow::Gui {

ListView::ListView(const ListViewDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    store = Gtk::TreeStore::create(columns);
    treeView = Gtk::manage(new Gtk::TreeView(store));
    treeView->append_column("", columns.text);
    treeView->set_headers_visible(false);
    treeView->set_enable_search(false);

    scrolled = Gtk::manage(new Gtk::ScrolledWindow());
    scrolled->set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);
    scrolled->set_shadow_type(Gtk::SHADOW_IN);
    scrolled->add(*treeView);
    if (descriptor.Width > 0 && descriptor.Height > 0) {
        scrolled->set_size_request(descriptor.Width, descriptor.Height);
    }
    areaOf(parent)->put(*scrolled, descriptor.Left, descriptor.Top);
    scrolled->show_all();

    setItems(descriptor.Items);
    std::vector<int> path = descriptor.SelectedIndex;
    for (int& position : path) --position;
    setSelected(path);

    changed = treeView->get_selection()->signal_changed().connect([this] {
        if (!updating && onSelectionChanged) onSelectionChanged();
    });
}

ListView::~ListView() {
    changed.disconnect();
    delete scrolled;
}

void ListView::insertItems(const std::vector<ListItem>& items, const Gtk::TreeIter* parent) {
    for (const ListItem& item : items) {
        Gtk::TreeIter row = parent ? store->append((*parent)->children()) : store->append();
        (*row)[columns.text] = item.Text;
        insertItems(item.Children, &row);
    }
}

void ListView::setItems(const std::vector<ListItem>& items) {
    updating = true;
    store->clear();
    bool tree = false;
    for (const ListItem& item : items) tree = tree || !item.Children.empty();
    treeView->set_show_expanders(tree);
    insertItems(items, nullptr);
    updating = false;
}

void ListView::setSelected(const std::vector<int>& path) {
    updating = true;
    Glib::RefPtr<Gtk::TreeSelection> selection = treeView->get_selection();
    Gtk::TreePath treePath;
    for (int position : path) treePath.push_back(position);
    if (path.empty() || !store->get_iter(treePath)) {
        selection->unselect_all();
    } else {
        treeView->expand_to_path(treePath);
        selection->select(treePath);
        treeView->scroll_to_row(treePath);
    }
    updating = false;
}

std::vector<int> ListView::getSelected() const {
    std::vector<int> path;
    Gtk::TreeIter row = treeView->get_selection()->get_selected();
    if (!row) return path;
    Gtk::TreePath treePath = store->get_path(row);
    for (int position : treePath) path.push_back(position);
    return path;
}

void ListView::setBounds(int left, int top, int width, int height) {
    moveWidget(*scrolled, left, top);
    if (width > 0 && height > 0) {
        scrolled->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
