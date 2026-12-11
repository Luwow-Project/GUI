#include "ControlNodes/ListView.h"
#include "Window.h"

#include <gtkmm/scrolledwindow.h>
#include <gtkmm/treestore.h>
#include <gtkmm/treeview.h>

namespace Luwow::Gui {

namespace {

struct Columns : Gtk::TreeModelColumnRecord {
    Gtk::TreeModelColumn<Glib::ustring> text;
    Columns() { add(text); }
};

// Every list's, made once and kept: at exit GTK may already be gone
const Columns& columns() {
    static const Columns* made = new Columns();
    return *made;
}

void insertItems(Gtk::TreeStore& store, const std::vector<ListItem>& items, const Gtk::TreeIter* parent) {
    for (const ListItem& item : items) {
        Gtk::TreeIter row = parent ? store.append((*parent)->children()) : store.append();
        (*row)[columns().text] = item.Text;
        insertItems(store, item.Children, &row);
    }
}

} // namespace

void ListView::createNative(Control* parent, size_t position) {
    (void)position;
    Glib::RefPtr<Gtk::TreeStore> model = Gtk::TreeStore::create(columns());
    store = model.get();
    treeView = Gtk::manage(new Gtk::TreeView(model));
    treeView->append_column("", columns().text);
    treeView->set_headers_visible(false);
    treeView->set_enable_search(false);

    scrolled = Gtk::manage(new Gtk::ScrolledWindow());
    scrolled->set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);
    scrolled->set_shadow_type(Gtk::SHADOW_IN);
    scrolled->add(*treeView);
    if (properties.Width > 0 && properties.Height > 0) {
        scrolled->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*scrolled, properties.Left, properties.Top);
    scrolled->show_all();

    setItems(properties.Items);
    std::vector<int> path = properties.SelectedIndex;
    for (int& index : path) --index;
    setSelected(path);

    changed = treeView->get_selection()->signal_changed().connect([this] {
        if (!updating) selectionChanged();
    });
}

// The store goes with its tree view
void ListView::destroyNative() {
    changed.disconnect();
    delete scrolled;
    store = nullptr;
}

void* ListView::getNativeHandle() const {
    return treeView->gobj();
}

void ListView::setItems(const std::vector<ListItem>& items) {
    updating = true;
    store->clear();
    bool tree = false;
    for (const ListItem& item : items) tree = tree || !item.Children.empty();
    treeView->set_show_expanders(tree);
    insertItems(*store, items, nullptr);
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
