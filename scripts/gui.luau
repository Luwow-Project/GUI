-- This is the type system for the GUI API as it exists in C++ code.

--[=[
	A handler's link to its signal.
]=]
export type Connection = {
	read Connected: boolean,
	Disconnect: (self: Connection) -> (),
}

--[=[
	An event that handlers connect to. T... are the values it's fired with.
]=]
export type Signal<T...> = {
	Connect: (self: Signal<T...>, handler: (T...) -> ()) -> Connection,
	Once: (self: Signal<T...>, handler: (T...) -> ()) -> Connection,
	Wait: (self: Signal<T...>) -> T...,
}

--[=[
	A Size's width and height, or a Position's x and y, in pixels. `{ 400, 300 }`
]=]
export type Vector = { number }

--[=[
	The descriptor types for each component, which gui.createComponent and add take. Their fields are read-only,
	so a table literal matches the overload of its Type.

	A name is unique among its siblings, and remove takes it in place of the child.
]=]

--[=[
	A descriptor's Children: an array of descriptors, descriptors keyed by their Names, or both.
]=]
export type Children<D> = { read [number]: D } | { read [string]: D }

export type WindowDescriptor = {
	read Type: "Window",
	read Name: string?,
	read Title: string,
	read Size: Vector?,
	read Position: Vector?,
	read Children: Children<ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | TextAreaDescriptor | DropdownDescriptor | CheckboxDescriptor | ListViewDescriptor | CanvasDescriptor | PanelDescriptor | SplitViewDescriptor | ProgressBarDescriptor | RibbonDescriptor | MenuBarDescriptor>?,
}

export type ButtonDescriptor = {
	read Type: "Button",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Caption: string,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
	-- Connected to OnPressed
	read OnPressed: (() -> ())?,
}

export type TextLabelDescriptor = {
	read Type: "TextLabel",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Text: string,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
}

export type TextBoxDescriptor = {
	read Type: "TextBox",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Text: string?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
	-- Connected to OnCommitted
	read OnCommitted: ((enterPressed: boolean) -> ())?,
}

--[=[
	A native frame with its title, holding controls placed from its top left. They move, hide and are cut off with it.
	In a SplitView it's one of its two panes, which the SplitView places and sizes, so its Size and Position aren't used.
]=]
export type PanelDescriptor = {
	read Type: "Panel",
	read Name: string?,
	-- The Window, Panel or SplitView it's added to by gui.createComponent. Not in a Children table or add, which add it
	-- already.
	read Parent: Control?,
	read Order: number?,
	read Title: string?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read Children: Children<ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | TextAreaDescriptor | DropdownDescriptor | CheckboxDescriptor | ListViewDescriptor | CanvasDescriptor | PanelDescriptor | SplitViewDescriptor | ProgressBarDescriptor | RibbonDescriptor>?,
}

--[=[
	Two Panels side by side, or one above the other when its Orientation is "Vertical", with a divider between them
	that the user drags, resizing both. DividerPosition is the first panel's width, or height when they're one above
	the other, in pixels. The first panel keeps it as the SplitView is resized, and the second takes the rest. 0 leaves
	it to the platform.
]=]
export type SplitViewDescriptor = {
	read Type: "SplitView",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Orientation: ("Horizontal" | "Vertical")?,
	read DividerPosition: number?,
	read MinimumPaneSizes: Vector?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read Children: Children<PanelDescriptor>?,
}

--[=[
	A bar showing how much of some work is done: its Value, from 0 to 1. While it's Indeterminate the work's length
	isn't known, so the bar moves on its own instead.
]=]
export type ProgressBarDescriptor = {
	read Type: "ProgressBar",
	read Name: string?,
	-- The Window, Panel or RibbonGroup it's added to by gui.createComponent. Not in a Children table or add, which add
	-- it already.
	read Parent: Control?,
	read Order: number?,
	read Value: number?,
	read Indeterminate: boolean?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
}

--[=[
	The platform's tabs, each showing a page of groups of controls. SelectedTab is the 1-based position of the tab
	shown, the first by default.
]=]
export type RibbonDescriptor = {
	read Type: "Ribbon",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read SelectedTab: number?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read Children: Children<RibbonTabDescriptor>?,
}

-- One of a Ribbon's tabs, its Title on the tab, with a page its groups are put on side by side
export type RibbonTabDescriptor = {
	read Type: "RibbonTab",
	read Name: string?,
	-- The Ribbon it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Title: string?,
	read Children: Children<RibbonGroupDescriptor>?,
}

--[=[
	A titled native frame on a ribbon tab's page, holding controls laid out left to right in order at their Size. Their
	Position isn't used, and one that isn't Visible takes no room. The group is as wide as they are, and as tall as the
	page.
]=]
export type RibbonGroupDescriptor = {
	read Type: "RibbonGroup",
	read Name: string?,
	-- The RibbonTab it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Title: string?,
	read Children: Children<ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | DropdownDescriptor | CheckboxDescriptor | ProgressBarDescriptor>?,
}

export type TextAreaDescriptor = {
	read Type: "TextArea",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Text: string?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
}

export type DropdownDescriptor = {
	read Type: "Dropdown",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Items: { string }?,
	-- The 1-based position of the item selected, 0 for none
	read SelectedIndex: number?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
}

export type CheckboxDescriptor = {
	read Type: "Checkbox",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Caption: string,
	read Checked: boolean?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
}

--[=[
	An item of a ListView: its text, or a table with its text and the items under it, which make the list a tree.
]=]
export type ListItem = string | { read Text: string, read Children: { read [number]: ListItem }? }

export type ListViewDescriptor = {
	read Type: "ListView",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Items: { read [number]: ListItem }?,
	-- The 1-based position of the item selected at each level, such as { 2, 1 }, or {} for none
	read SelectedIndex: { number }?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
}

--[=[
	A pointer on a Canvas. Its source is the mouse button, Button1 for the left one and for a touch or a pen, and
	Button2 for the right one. The mouse moving with no button held is Button1 too. Button3 is the scroll wheel.

	Its position is in pixels from the canvas's top left. For Button3 it's which way the wheel turned instead: x is 1
	right and -1 left, y is 1 up and -1 down, and 0 the way it didn't turn.

	Its pressure is from 0 to 1, and its angle from 0 to 359 degrees, both nil from a device that doesn't report them,
	such as a mouse.
]=]
export type PointerData = {
	source: string,
	position: { x: number, y: number },
	pressure: number?,
	angle: number?,
}

--[=[
	A color's red, green and blue, each 0 to 255. `{ 255, 128, 0 }`
]=]
export type Color = { number }

export type CanvasDescriptor = {
	read Type: "Canvas",
	read Name: string?,
	-- The Window or Panel it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Control?,
	read Order: number?,
	read Size: Vector?,
	read Position: Vector?,
	read Visible: boolean?,
	read Enabled: boolean?,
	read TextSize: number?,
	-- Connected to PointerDown
	read PointerDown: ((pointerData: PointerData) -> ())?,
	-- Connected to PointerMove
	read PointerMove: ((pointerData: PointerData) -> ())?,
	-- Connected to PointerUp
	read PointerUp: ((pointerData: PointerData) -> ())?,
}

export type MenuItemDescriptor = {
	read Type: "MenuItem",
	read Name: string?,
	-- The control it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Menu?,
	read Order: number?,
	read Title: string,
	-- Connected to OnSelected
	read OnSelected: (() -> ())?,
}

export type MenuDescriptor = {
	read Type: "Menu",
	read Name: string?,
	-- The control it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: MenuBar?,
	read Order: number?,
	read Title: string,
	read Children: Children<MenuItemDescriptor>?,
}

export type MenuBarDescriptor = {
	read Type: "MenuBar",
	read Name: string?,
	-- The control it's added to by gui.createComponent. Not in a Children table or add, which add it already.
	read Parent: Window?,
	read Order: number?,
	read Children: Children<MenuDescriptor>?,
}

export type Descriptor = WindowDescriptor | ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | TextAreaDescriptor | DropdownDescriptor | CheckboxDescriptor | ListViewDescriptor | CanvasDescriptor | PanelDescriptor | SplitViewDescriptor | ProgressBarDescriptor | RibbonDescriptor | RibbonTabDescriptor | RibbonGroupDescriptor | MenuBarDescriptor | MenuDescriptor | MenuItemDescriptor

export type FileDialogFilter = {
	Name: string,
	Extensions: { string },
}

export type FileDialogDescriptor = {
	Type: "FileDialog",
	Mode: "OpenFile" | "OpenFiles" | "OpenFolder" | "SaveFile",
	Title: string?,
	InitialDirectory: string?,
	DefaultFileName: string?,
	Filters: { FileDialogFilter }?,
}

--[=[
	A component at runtime, made from its descriptor. Every other control type is a Control and its own members.
	A control has no Parent while it's detached, until it's added to another.
]=]
export type Control = {
	read Name: string?,
	-- The descriptor's Type
	read ClassName: string,
	-- nil for a window
	read Parent: Control?,

	--[=[
		The control's children, in order. Of those in a window, one earlier is in front of those after it where they
		overlap.
	]=]
	getChildren: (self: Control) -> { Control },

	--[=[
		The control's children of a type, in order.

		@param type The children's Type, also their ClassName, such as "Button".
	]=]
	getChildrenOfType: ((self: Control, type: "Window") -> { Window })
		& ((self: Control, type: "Button") -> { Button })
		& ((self: Control, type: "TextLabel") -> { TextLabel })
		& ((self: Control, type: "TextBox") -> { TextBox })
		& ((self: Control, type: "TextArea") -> { TextArea })
		& ((self: Control, type: "Dropdown") -> { Dropdown })
		& ((self: Control, type: "Checkbox") -> { Checkbox })
		& ((self: Control, type: "ListView") -> { ListView })
		& ((self: Control, type: "Canvas") -> { Canvas })
		& ((self: Control, type: "Panel") -> { Panel })
		& ((self: Control, type: "SplitView") -> { SplitView })
		& ((self: Control, type: "ProgressBar") -> { ProgressBar })
		& ((self: Control, type: "Ribbon") -> { Ribbon })
		& ((self: Control, type: "RibbonTab") -> { RibbonTab })
		& ((self: Control, type: "RibbonGroup") -> { RibbonGroup })
		& ((self: Control, type: "MenuBar") -> { MenuBar })
		& ((self: Control, type: "Menu") -> { Menu })
		& ((self: Control, type: "MenuItem") -> { MenuItem }),

	--[=[
		A signal fired with the property's new value when it's set.

		@param property The name of one of the control's properties.
	]=]
	bindToPropertyChanged: (self: Control, property: string) -> Signal<any>,
}

export type Window = Control & {
	Title: string,
	Size: Vector,
	Position: Vector,
	-- The size of the area its controls are placed in, inside its frame and below its menu bar. It changes with the
	-- window's size, firing its Changed signal.
	read AbsoluteSize: Vector,

	--[=[
		Adds a Button, text control, Dropdown, Checkbox, ListView, Canvas, Panel, SplitView, ProgressBar, Ribbon or MenuBar: a descriptor made
		into a new control, its own Children too, or a detached control from gui.createComponent.

		@param child The child's descriptor, or a detached control.
		@param at The child's 1-based position, or a child to put it before, which puts it in front of that child. The
		end, behind the others, when it's left out.
		@return The child control. The type of a control made with gui.createComponent is exact, so a script that needs it
		can add that control.
	]=]
	add: (
		self: Window,
		child: ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | TextAreaDescriptor | DropdownDescriptor | CheckboxDescriptor | ListViewDescriptor | CanvasDescriptor | PanelDescriptor | SplitViewDescriptor | ProgressBarDescriptor | RibbonDescriptor | MenuBarDescriptor | Control,
		at: (number | Control)?
	) -> Button | TextLabel | TextBox | TextArea | Dropdown | Checkbox | ListView | Canvas | Panel | SplitView | ProgressBar | Ribbon | MenuBar,

	--[=[
		Takes a child and its children away. Their controls can't be used after.

		@param child The child control, its Name, or its 1-based position.
	]=]
	remove: (self: Window, child: Control | string | number) -> (),

	--[=[
		Shows the window.
	]=]
	show: (self: Window) -> (),

	--[=[
		Closes the window. Its controls stay, but nothing can be added to it.
	]=]
	close: (self: Window) -> (),
}

--[=[
	What every control in a window has. A control that isn't Visible is hidden, and one that isn't Enabled can't be
	used, its children too. AbsoluteSize is the size it has on screen, which the platform may make other than its
	Size, such as a Dropdown's height. It's read from the native control each time, `{ 0, 0 }` while the control is
	detached. Its Changed signal fires as the platform resizes the control: its Size set, a SplitView's divider moved,
	or the window laid out. On Linux it's the size GTK gave the control while it's shown, and otherwise GTK's minimum
	size for it, a hidden control's too, which is at least its Size. A SplitView's panel that isn't shown has the part
	of the SplitView it'll be given.
]=]
export type DefaultControl = Control & {
	Size: Vector,
	Position: Vector,
	Visible: boolean,
	Enabled: boolean,
	read AbsoluteSize: Vector,
}

--[=[
	What every control with text has too. TextSize is the height of its text in pixels, 0 for the platform's, and a
	Canvas's is that of what drawText draws.
]=]
export type DefaultTextControl = DefaultControl & {
	TextSize: number,
}

export type Button = DefaultTextControl & {
	Caption: string,
	-- Fired when the button is pressed
	read OnPressed: Signal<>,
}

export type TextLabel = DefaultTextControl & {
	Text: string,
}

--[=[
	A single-line text field. OnCommitted fires when the user commits its text: with true when they press Enter in it,
	and false when the focus leaves it, so a script can use the text then rather than as each key changes it.
]=]
export type TextBox = DefaultTextControl & {
	Text: string,
	read OnCommitted: Signal<boolean>,
}

--[=[
	A native frame with its title, holding controls placed from its top left. They move, hide and are cut off with it.
	In a SplitView it's one of its two panes, which the SplitView places and sizes, so its Size and Position aren't
	used, and its AbsoluteSize is the size it's given.
]=]
export type Panel = DefaultControl & {
	Title: string,

	--[=[
		Adds a Button, text control, Dropdown, Checkbox, ListView, Canvas, Panel, SplitView, ProgressBar or Ribbon: a descriptor made into a
		new control, its own Children too, or a detached control from gui.createComponent.

		@param child The child's descriptor, or a detached control.
		@param at The child's 1-based position, or a child to put it before, which puts it in front of that child. The
		end, behind the others, when it's left out.
		@return The child control.
	]=]
	add: (
		self: Panel,
		child: ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | TextAreaDescriptor | DropdownDescriptor | CheckboxDescriptor | ListViewDescriptor | CanvasDescriptor | PanelDescriptor | SplitViewDescriptor | ProgressBarDescriptor | RibbonDescriptor | Control,
		at: (number | Control)?
	) -> Button | TextLabel | TextBox | TextArea | Dropdown | Checkbox | ListView | Canvas | Panel | SplitView | ProgressBar | Ribbon,

	--[=[
		Takes a child and its children away. Their controls can't be used after.

		@param child The child control, its Name, or its 1-based position.
	]=]
	remove: (self: Panel, child: Control | string | number) -> (),

	--[=[
		How far in from each edge the inside of its frame is, its title included at the top, in pixels, which the
		platform's frame and font decide. All 0 while it's detached.
	]=]
	getContentInset: (self: Panel) -> { Left: number, Top: number, Right: number, Bottom: number },
}

--[=[
	Two Panels side by side, or one above the other when its Orientation is "Vertical", with a divider between them
	that the user drags, resizing both. Its DividerPosition is the first panel's width or height in pixels, rounded to
	a whole pixel when it's set. It's where the divider is, which changes as it's dragged, as the platform places it
	while it's 0, and as it's kept within the SplitView, firing its Changed signal. The first panel keeps it as the
	SplitView is resized, and the second takes the rest. A single panel fills it.
]=]
export type SplitView = DefaultControl & {
	Orientation: "Horizontal" | "Vertical",
	DividerPosition: number,
	-- The least width, or height when they're one above the other, of the first panel and the second, `{ 0, 0 }` for
	-- none. The divider can't be dragged or set past them, and is kept within them as the SplitView is resized. The
	-- first's wins when there isn't room for both.
	MinimumPaneSizes: Vector,

	--[=[
		Adds a Panel, of two at most: a descriptor made into a new control, its own Children too, or a detached Panel.

		@param child The panel's descriptor, or a detached Panel.
		@param at The panel's 1-based position, or a panel to put it before. The end when it's left out.
		@return The panel.
	]=]
	add: (self: SplitView, child: PanelDescriptor | Panel, at: (number | Control)?) -> Panel,

	--[=[
		Takes a panel and its children away. Their controls can't be used after.

		@param child The panel, its Name, or its 1-based position.
	]=]
	remove: (self: SplitView, child: Control | string | number) -> (),
}

--[=[
	The platform's progress bar, showing how much of some work is done: its Value, from 0 to 1. While it's
	Indeterminate the work's length isn't known, so the bar moves on its own instead.
]=]
export type ProgressBar = DefaultControl & {
	Value: number,
	Indeterminate: boolean,
}

--[=[
	The platform's tabs, each showing a page of groups of controls, laid out side by side from the page's left. Its
	SelectedTab is the 1-based position of the tab shown, 0 while it has none. It changes as the user picks a tab, and
	as tabs are added and removed, firing its Changed signal.
]=]
export type Ribbon = DefaultControl & {
	SelectedTab: number,

	--[=[
		Adds a RibbonTab: a descriptor made into a new tab, its own Children too, or a detached RibbonTab.

		@param child The tab's descriptor, or a detached RibbonTab.
		@param at The tab's 1-based position, or a tab to put it before. The end when it's left out.
		@return The tab.
	]=]
	add: (self: Ribbon, child: RibbonTabDescriptor | RibbonTab, at: (number | Control)?) -> RibbonTab,

	--[=[
		Takes a tab and its groups away. Their controls can't be used after.

		@param child The tab, its Name, or its 1-based position.
	]=]
	remove: (self: Ribbon, child: Control | string | number) -> (),
}

-- One of a Ribbon's tabs, its Title on the tab, with a page its groups are put on side by side
export type RibbonTab = Control & {
	Title: string,

	--[=[
		Adds a RibbonGroup: a descriptor made into a new group, its own Children too, or a detached RibbonGroup.

		@param child The group's descriptor, or a detached RibbonGroup.
		@param at The group's 1-based position, or a group to put it before. The end when it's left out.
		@return The group.
	]=]
	add: (self: RibbonTab, child: RibbonGroupDescriptor | RibbonGroup, at: (number | Control)?) -> RibbonGroup,

	--[=[
		Takes a group and its controls away. Their controls can't be used after.

		@param child The group, its Name, or its 1-based position.
	]=]
	remove: (self: RibbonTab, child: Control | string | number) -> (),
}

--[=[
	A titled native frame on a ribbon tab's page, holding controls laid out left to right in order at their Size,
	Positions unused. One that isn't Visible takes no room. It's as wide as they are, and as tall as the page.
]=]
export type RibbonGroup = Control & {
	Title: string,

	--[=[
		Adds a Button, TextLabel, TextBox, Dropdown, Checkbox or ProgressBar: a descriptor made into a new control, or
		a detached control from gui.createComponent.

		@param child The control's descriptor, or a detached control.
		@param at The control's 1-based position, or a control to put it before. The end when it's left out.
		@return The control.
	]=]
	add: (
		self: RibbonGroup,
		child: ButtonDescriptor | TextLabelDescriptor | TextBoxDescriptor | DropdownDescriptor | CheckboxDescriptor | ProgressBarDescriptor | Control,
		at: (number | Control)?
	) -> Button | TextLabel | TextBox | Dropdown | Checkbox | ProgressBar,

	--[=[
		Takes a control away. It can't be used after.

		@param child The control, its Name, or its 1-based position.
	]=]
	remove: (self: RibbonGroup, child: Control | string | number) -> (),
}

export type TextArea = DefaultTextControl & {
	Text: string,
}

--[=[
	A list of items the user picks one of. Its SelectedIndex changes when they do, firing its Changed signal.
]=]
export type Dropdown = DefaultTextControl & {
	-- A new table each time it's read. Setting a shorter list leaves no item selected when the selected one is gone.
	Items: { string },
	-- The 1-based position of the item selected, 0 for none
	SelectedIndex: number,
}

--[=[
	A check box with its caption. Its Checked changes when the user clicks it, firing its Changed signal.
]=]
export type Checkbox = DefaultTextControl & {
	Caption: string,
	Checked: boolean,
}

--[=[
	A scrolling list of items the user picks one of, a tree when an item has items under it. Its SelectedIndex changes
	when they do, firing its Changed signal.
]=]
export type ListView = DefaultTextControl & {
	-- A new table each time it's read. Setting items without the selected one leaves no item selected.
	Items: { ListItem },
	-- The 1-based position of the item selected at each level, such as { 2, 1 }, or {} for none
	SelectedIndex: { number },
}

--[=[
	A surface drawn on with its methods, or by other libraries through its native handle. What's drawn stays, in the
	order it was drawn, until clear. Each shape drawn is drawn over what's there, and only the part of the canvas it covers
	is shown again. A mouse button, a touch or a pen pressed on it fires PointerDown, and its release fires PointerUp: a
	mouse button's where it's released, even off the canvas. PointerMove fires when the mouse or a pen moves over the
	canvas, or anywhere while a button pressed on it is held, and when a touch on it moves. A turn of the scroll wheel
	fires PointerDown and PointerUp at once, as Button3, with the way it turned in place of where. While the canvas
	isn't Enabled none of them fires.
]=]
export type Canvas = DefaultTextControl & {
	read PointerDown: Signal<PointerData>,
	read PointerMove: Signal<PointerData>,
	read PointerUp: Signal<PointerData>,

	--[=[
		Draws a line.

		@param from Where it starts, in pixels from the canvas's top left.
		@param to Where it ends.
		@param color Black when it's left out.
		@param thickness In pixels, 1 when it's left out.
	]=]
	drawLine: (self: Canvas, from: Vector, to: Vector, color: Color?, thickness: number?) -> (),

	--[=[
		Draws a rectangle's 1 pixel outline, or fills it.

		@param position Its top left, in pixels from the canvas's top left.
		@param size Its width and height.
		@param color Black when it's left out.
		@param filled Whether it's filled, false when it's left out.
	]=]
	drawRect: (self: Canvas, position: Vector, size: Vector, color: Color?, filled: boolean?) -> (),

	--[=[
		Draws text in the platform's font.

		@param text The text.
		@param position Its top left, in pixels from the canvas's top left.
		@param color Black when it's left out.
		@param size Its height in pixels. The canvas's TextSize when it's left out or 0.
	]=]
	drawText: (self: Canvas, text: string, position: Vector, color: Color?, size: number?) -> (),

	--[=[
		Draws an image file's picture, such as a PNG's or a JPEG's, over what's drawn, its transparent parts too.

		@param data The file's contents.
		@param position Its top left, in pixels from the canvas's top left.
		@param size Its width and height, each more than 0, stretching it. Its own when it's left out.
	]=]
	drawImage: (self: Canvas, data: buffer, position: Vector, size: Vector?) -> (),

	--[=[
		Cuts what's drawn after it off outside a rectangle, until it's set again. What's drawn before keeps its own.
		With no arguments, nothing drawn after it is cut off.

		@param position The rectangle's top left.
		@param size Its width and height, 0 or more.
	]=]
	setClip: (self: Canvas, position: Vector?, size: Vector?) -> (),

	--[=[
		Takes away everything drawn, and the clip rectangle.
	]=]
	clear: (self: Canvas) -> (),
}

export type MenuBar = Control & {
	--[=[
		Adds a Menu: a descriptor made into a new control, its own Children too, or a detached Menu.

		@param child The menu's descriptor, or a detached Menu.
		@param at The menu's 1-based position, or a menu to put it before. The end when it's left out.
		@return The Menu control.
	]=]
	add: (
		self: MenuBar,
		child: MenuDescriptor | Menu,
		at: (number | Control)?
	) -> Menu,

	--[=[
		Takes a menu and its items away. Their controls can't be used after.

		@param child The menu control, its Name, or its 1-based position.
	]=]
	remove: (self: MenuBar, child: Control | string | number) -> (),
}

export type Menu = Control & {
	Title: string,

	--[=[
		Adds a MenuItem: a descriptor made into a new control, or a detached MenuItem.

		@param child The item's descriptor, or a detached MenuItem.
		@param at The item's 1-based position, or an item to put it before. The end when it's left out.
		@return The MenuItem control.
	]=]
	add: (
		self: Menu,
		child: MenuItemDescriptor | MenuItem,
		at: (number | Control)?
	) -> MenuItem,

	--[=[
		Takes an item away. Its control can't be used after.

		@param child The item control, its Name, or its 1-based position.
	]=]
	remove: (self: Menu, child: Control | string | number) -> (),
}

export type MenuItem = Control & {
	Title: string,
	-- Fired when the item is selected
	read OnSelected: Signal<>,
}

local gui = {}

--[=[
	Creates the component of the descriptor's Type, with its Children. A Window is made at once. Any other
	component is added to its descriptor's Parent, as add would, or is detached, with no parent, until it's added to a
	control with add. It appears once it's in a window's tree. A detached control's properties can be set meanwhile.

	@param descriptor The descriptor of any component.
	@return The new control.
]=]

gui.createComponent = (nil :: any) :: ((descriptor: WindowDescriptor) -> Window)
	& ((descriptor: ButtonDescriptor) -> Button)
	& ((descriptor: TextLabelDescriptor) -> TextLabel)
	& ((descriptor: TextBoxDescriptor) -> TextBox)
	& ((descriptor: TextAreaDescriptor) -> TextArea)
	& ((descriptor: DropdownDescriptor) -> Dropdown)
	& ((descriptor: CheckboxDescriptor) -> Checkbox)
	& ((descriptor: ListViewDescriptor) -> ListView)
	& ((descriptor: CanvasDescriptor) -> Canvas)
	& ((descriptor: PanelDescriptor) -> Panel)
	& ((descriptor: SplitViewDescriptor) -> SplitView)
	& ((descriptor: ProgressBarDescriptor) -> ProgressBar)
	& ((descriptor: RibbonDescriptor) -> Ribbon)
	& ((descriptor: RibbonTabDescriptor) -> RibbonTab)
	& ((descriptor: RibbonGroupDescriptor) -> RibbonGroup)
	& ((descriptor: MenuBarDescriptor) -> MenuBar)
	& ((descriptor: MenuDescriptor) -> Menu)
	& ((descriptor: MenuItemDescriptor) -> MenuItem)
	& ((descriptor: Descriptor) -> Control)

--[=[
	Shows a native file or folder picker dialog.

	@param descriptor The file dialog descriptor that defines the picker mode and options.
	@param parent An optional parent Window used as the dialog owner.
	@return A list of selected paths, or nil if the dialog was cancelled.
]=]
gui.showFileDialog = (nil :: any) :: (descriptor: FileDialogDescriptor, parent: Window?) -> { string }?

export type Gui = typeof(gui)

return table.freeze(gui)
