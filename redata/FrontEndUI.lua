-- wkbai menus: the main menu and its screens, and the in-game menu (Esc).
--
-- Drawn with the original's interface art and bitmap fonts. Positions are in pixels of a
-- 1920x1080 window (the original draws its menus at native pixel size; these are measured
-- from it) and scale with the window height; x is relative to the window's centre.
--
-- Extending:
--  * a main menu entry: add a line to MainMenuItems (the column re-spaces itself);
--  * an in-game menu entry: add a line to InGameMenuItems;
--  * a setting: register it in interface/MenuOptions.cpp (it appears on its Options page);
--  * a screen: add a table with draw() to Screens and open it with push("name").

---------------------------------------------------------------------------- Art and text

local ART = {
	button = "Interface\\InGame\\Menus\\Background ",           -- Left/Middle/Right, _High, _Dep
	tab = "Interface\\FrontEnd\\Tab_",                          -- Left/Middle/Right, _High, _Dep
	slider = "Interface\\InGame\\Menus\\Slider.tga",
	sliderGrey = "Interface\\InGame\\Menus\\Slider_Grey.tga",
	knob = "Interface\\InGame\\Menus\\Slider Button.tga",
	knobGrey = "Interface\\InGame\\Menus\\Slider Button_Grey.tga",
	frame = "Interface\\InGame\\Menus\\Backgrounds\\",         -- the gold dialog frame
	listSelection = "Interface\\InGame\\Menus\\List_Selection.tga",
	listRollover = "Interface\\InGame\\Menus\\List_Rollover.tga",
	sky = "Interface\\FrontEnd\\Background_Scroll_1.tga",
	map = "Interface\\FrontEnd\\Background_Scroll_2.tga",
	army = "Interface\\FrontEnd\\Background_Static_2.tga",
	sea = "Interface\\FrontEnd\\Sea_Background_Static.tga",
	logo = "Interface\\FrontEnd\\Warrior Kings Logo.tga",
}

local FONT_TITLE = "Morpheus 40"
local FONT_BUTTON = "Morpheus 20"
local FONT_SMALL_BUTTON = "Morpheus 15"
local FONT_LIST = "Proportional 15"
local FONT_TEXT = "Proportional 20"

-- 0xAABBGGRR
local WHITE = 0xFFFFFFFF
local GREY = 0xFF8C8C8C
local DARK_GREY = 0xFF5A5A5A
local YELLOW = 0xFF46C8E6       -- the list text
local PANEL_FILL = 0x46100A30
local PANEL_BORDER = 0xFF1A14B4
local DIM = 0x99000000

-- The in-game help (wkbai/help/Help.h): each control tells it its help ids, "a|b|c", the first
-- with a page wins. T() remembers the language key of each text it gave, so a button's help id
-- doesn't depend on the language (FRONT_END_MAIN_MENU_SKIRMISH); a readable one follows
-- ("ui/frontend/main/skirmish"). While a row of one setting is drawn, FE_Help.context names the
-- setting ("option/cameraSnapping") for every control in it.
-- (a global table: the file's main chunk is at Lua's limit of 200 locals)
FE_Help = { textKey = {}, screen = "", context = nil }
-- wkbai's own texts (Localization.h): tr("key", "English"[, { place = value }]) where a text is
-- drawn; in a table made as the script loads, trk("key", "English") inside FE_Texts{ ... }, which
-- gives it in the language of the moment it is read
function trk(key, english) return { trKey = key, english = english } end
function FE_Texts(source)
	return setmetatable({}, {
		__index = function(_, k)
			local v = source[k]
			if type(v) == "table" and v.trKey then return tr(v.trKey, v.english) end
			return v
		end,
		__newindex = source,
		__len = function() return #source end,
	})
end
local function T(key)
	local t = getText(key)
	FE_Help.textKey[t] = key
	return t
end
function FE_Help.slug(text)
	return (string.gsub(string.gsub(string.gsub(string.lower(trSource(text)), " ", "-"), "[^%w%-]", ""), "%-%-+", "-"))
end
-- text: a control's label (its language key and its slug); part: a name of its own (a setting key)
function FE_Help.idsFor(text, part)
	local H = FE_Help
	if H.context then return H.context end
	local ids = {}
	if text and H.textKey[text] then ids[#ids + 1] = H.textKey[text] end
	local name = part or (text and H.slug(text)) or ""
	if name ~= "" then
		ids[#ids + 1] = "ui/frontend/" .. H.screen .. "/" .. name
		ids[#ids + 1] = "ui/frontend/" .. H.screen .. "/**/" .. name
		-- the multiplayer lobbies are the skirmish lobby's screens with more in them
		if H.screen == "mphost" or H.screen == "mpguest" then
			ids[#ids + 1] = "ui/frontend/skirmish/" .. name
			ids[#ids + 1] = "ui/frontend/skirmish/**/" .. name
		end
	end
	return table.concat(ids, "|")
end

---------------------------------------------------------------------------- Layout and input

local W, H, S = 1920, 1080, 1
local function X(rx) return W / 2 + (rx - 960) * S end
local function Y(ry) return ry * S end
local function L(v) return v * S end

local mouse = { x = 0, y = 0, down = false, pressed = false, released = false, wheel = 0, blocked = false }
local activeDrag = nil -- the slider being dragged

local function inside(x, y, w, h)
	return mouse.x >= x and mouse.x < x + w and mouse.y >= y and mouse.y < y + h
end

local function hovered(x, y, w, h)
	return not mouse.blocked and activeDrag == nil and inside(x, y, w, h)
end

---------------------------------------------------------------------------- Widgets

-- Text centred in a box; at most maxWidth wide: a longer one (a translation) is drawn smaller
local function centredText(font, text, x, y, w, h, colour, maxWidth)
	local scale = S
	if maxWidth then
		local full = textWidth(font, text, scale)
		if full > maxWidth and maxWidth > 0 then scale = scale * maxWidth / full end
	end
	local tw = textWidth(font, text, scale)
	local th = fontHeight(font, scale)
	drawText(font, x + (w - tw) / 2, y + (h - th) / 2, text, colour, scale)
end

-- Where the silver rim lies in the three-part art (in its pixels): the box a widget is given
-- is the rim's box, as in the original (its 203x38 menu buttons are the rim's size)
local BUTTON_RIM = { width = 52, height = 52, top = 7, bottom = 42, left = 10, right = 43 }
local TAB_RIM = { width = 52, height = 55, top = 3, bottom = 50, left = 6, right = 45 }

-- Left cap, stretched middle, right cap, scaled so that the rim fills the box
local function threeSlice(prefix, suffix, rim, x, y, w, h, colour)
	local k = h / (rim.bottom - rim.top)
	local ah, ay = rim.height * k, y - rim.top * k
	local cw = rim.width * k
	local x0 = x - rim.left * k
	local x1 = x + w + (rim.width - rim.right) * k
	if x1 - x0 < 2 * cw then cw = (x1 - x0) / 2 end
	drawImage(prefix .. "Left" .. suffix .. ".tga", x0, ay, cw, ah, colour)
	drawImage(prefix .. "Middle" .. suffix .. ".tga", x0 + cw, ay, x1 - x0 - 2 * cw, ah, colour)
	drawImage(prefix .. "Right" .. suffix .. ".tga", x1 - cw, ay, cw, ah, colour)
end

-- A menu button; returns true when clicked
-- help: its help ids, where its text doesn't name it (a value it steps through, a key)
local function button(text, x, y, w, h, enabled, selected, help)
	if enabled == nil then enabled = true end
	uiElement("button:" .. trSource(text), text, x, y, w, h, enabled, help or FE_Help.idsFor(text)) -- agent control's registry, the help
	local hot = enabled and hovered(x, y, w, h)
	local suffix = ""
	if selected or (hot and mouse.down) then suffix = "_Dep" elseif hot then suffix = "_High" end
	threeSlice(ART.button, suffix, BUTTON_RIM, x, y, w, h)
	local font = (h < L(30)) and FONT_SMALL_BUTTON or FONT_BUTTON
	-- a label wider than the space inside the rims (an option's longer choice) takes the small font
	if font == FONT_BUTTON and textWidth(font, text, S) > w - L(40) then font = FONT_SMALL_BUTTON end
	centredText(font, text, x, y, w, h, enabled and WHITE or GREY, w - math.min(math.max(L(24), h * 0.9), w * 0.25))
	return hot and mouse.released
end

-- A slider over a 0..1 position; returns the new position
local function slider(id, pos, x, y, w, enabled, height, help)
	local h = height or w / 3
	uiElement("slider:" .. id, "", x, y, w, h, enabled, help or FE_Help.idsFor(nil, id))
	drawImage(enabled and ART.slider or ART.sliderGrey, x, y, w, h)
	-- the track runs between the rounded ends of the bar
	local x0, x1 = x + w * 0.06, x + w * 0.94
	local k = h * 0.7
	if enabled then
		if activeDrag == id then
			if mouse.down then
				pos = math.max(0, math.min(1, (mouse.x - x0) / (x1 - x0)))
			else
				activeDrag = nil
			end
		elseif hovered(x, y, w, h) and mouse.pressed then
			activeDrag = id
			pos = math.max(0, math.min(1, (mouse.x - x0) / (x1 - x0)))
		end
	end
	local kx = x0 + pos * (x1 - x0)
	drawImage(enabled and ART.knob or ART.knobGrey, kx - k / 2, y + (h - k) / 2, k, k)
	return pos
end

-- Tabs in a row; returns the index of the selected tab
local function tabs(labels, selected, x, y, h, enabledList, helps)
	local cx = x
	-- a row wider than the window (longer words in another language): all of them narrower
	local all, fit = 0, 1
	for _, label in ipairs(labels) do all = all + textWidth(FONT_BUTTON, label, S) + L(58) end
	if all > W - 2 * x and W > 2 * x then fit = (W - 2 * x) / all end
	for i, label in ipairs(labels) do
		local w = (textWidth(FONT_BUTTON, label, S) + L(56)) * fit
		local enabled = not enabledList or enabledList[i] ~= false
		local hot = enabled and hovered(cx, y, w, h)
		uiElement("tab:" .. trSource(label), label, cx, y, w, h, enabled, (helps and helps[i]) or FE_Help.idsFor(label))
		local suffix = (i == selected) and "_Dep" or (hot and "_High" or "")
		threeSlice(ART.tab, suffix, TAB_RIM, cx, y, w, h)
		centredText(FONT_BUTTON, label, cx, y, w, h, (i == selected) and WHITE or (enabled and GREY or DARK_GREY), w - L(50) * fit)
		if hot and mouse.released then selected = i end
		cx = cx + w + L(2) * fit
	end
	return selected
end

-- An image repeated over a box, at the given size per tile
local function tiled(path, x, y, w, h, size, colour)
	local ty = 0
	while ty < h do
		local th = math.min(size, h - ty)
		local tx = 0
		while tx < w do
			local tw = math.min(size, w - tx)
			drawImageUV(path, x + tx, y + ty, tw, th, 0, 0, tw / size, th / size, colour)
			tx = tx + size
		end
		ty = ty + size
	end
end

-- The panels of the original's list screens: a dark red tint with a red border; solid: the
-- dark brown of its settings pages
local function panel(x, y, w, h, solid)
	if solid then
		tiled(ART.frame .. "Middle.tga", x, y, w, h, L(50), 0xE6FFFFFF)
	else
		drawRect(x, y, w, h, PANEL_FILL)
	end
	drawFrame(x, y, w, h, PANEL_BORDER, L(2))
end

-- The gold frame of the original's dialogs (nine pieces of 50x50)
local function goldFrame(x, y, w, h)
	local c = L(50)
	tiled(ART.frame .. "Middle.tga", x + c / 2, y + c / 2, w - c, h - c, c)
	drawImage(ART.frame .. "Top.tga", x + c, y, w - 2 * c, c)
	drawImage(ART.frame .. "Bottom.tga", x + c, y + h - c, w - 2 * c, c)
	drawImage(ART.frame .. "Left.tga", x, y + c, c, h - 2 * c)
	drawImage(ART.frame .. "Right.tga", x + w - c, y + c, c, h - 2 * c)
	drawImage(ART.frame .. "Top_Left.tga", x, y, c, c)
	drawImage(ART.frame .. "Top_Right.tga", x + w - c, y, c, c)
	drawImage(ART.frame .. "Bottom_Left.tga", x, y + h - c, c, c)
	drawImage(ART.frame .. "Bottom_Right.tga", x + w - c, y + h - c, c, c)
end

-- A scrollbar for a list showing `rows` of `total` entries from `scroll` (the first in view),
-- in the track at tx, ty, tw, th: the thumb as long as the share in view; dragged, or a click
-- on the track jumps there. Returns the scroll position, kept in range. id names the drag.
-- (a global: the file's main chunk is at Lua's limit of 200 locals)
function FE_ScrollBar(id, scroll, rows, total, tx, ty, tw, th)
	local maxScroll = math.max(0, total - rows)
	if maxScroll == 0 then return 0 end
	local kh = math.max(L(40), th * rows / total)
	local function scrollAt(my) return math.floor((my - ty - kh / 2) / (th - kh) * maxScroll + 0.5) end
	if activeDrag == id then
		if mouse.down then scroll = scrollAt(mouse.y) else activeDrag = nil end
	elseif hovered(tx - L(4), ty, tw + L(8), th) and mouse.pressed then
		activeDrag = id
		scroll = scrollAt(mouse.y)
	end
	scroll = math.max(0, math.min(scroll, maxScroll))
	local ky = ty + (th - kh) * scroll / maxScroll
	drawRect(tx, ty, tw, th, PANEL_BORDER)
	drawRect(tx + L(2), ty + L(2), tw - L(4), th - L(4), DIM)
	local hot = activeDrag == id or hovered(tx - L(4), ky, tw + L(8), kh)
	-- (a muted brown, lighter while held or under the mouse; colours are 0xAABBGGRR)
	drawRect(tx + L(2), ky + L(2), tw - L(4), kh - L(4), hot and 0xFF5A7896 or 0xFF3C5470)
	return scroll
end

-- A scrolling list of text rows (a string, or { text, colour }); state = { selected = index,
-- scroll = first row }. Returns whether a row was double-clicked, and the row under the mouse.
local function listBox(state, items, x, y, w, h, help)
	local rowH = L(16)
	local rows = math.floor((h - L(8)) / rowH)
	if hovered(x, y, w, h) and mouse.wheel ~= 0 then
		state.scroll = state.scroll - mouse.wheel * 3
	end
	state.scroll = math.max(0, math.min(state.scroll, math.max(0, #items - rows)))
	-- more rows than fit: a scrollbar inside the box's right edge, the rows narrower by it
	local fullW = w
	if #items > rows then
		w = w - L(22)
		state.scroll = FE_ScrollBar(state, state.scroll, rows, #items, x + w + L(2), y + L(4), L(16), rows * rowH)
	end
	local activated, hoveredRow = false, nil
	pushClip(x, y, fullW, h)
	for r = 1, rows do
		local i = state.scroll + r
		local item = items[i]
		if not item then break end
		local ry = y + L(4) + (r - 1) * rowH
		if i == state.selected then
			drawImage(ART.listSelection, x + L(2), ry, w - L(4), rowH)
		elseif hovered(x, ry, w, rowH) then
			drawImage(ART.listRollover, x + L(2), ry, w - L(4), rowH)
		end
		local text, colour = item, YELLOW
		if type(item) == "table" then text, colour = item[1], item[2] or YELLOW end
		uiElement("item:" .. tostring(text), tostring(text), x, ry, w, rowH, true, help) -- (agent control: a row by its text; the list's help)
		drawText(FONT_LIST, x + L(8), ry, text, colour, S)
		-- more columns: { text, x from the row's left, colour }
		if type(item) == "table" and item.columns then
			for _, c in ipairs(item.columns) do drawText(FONT_LIST, x + L(8) + c[2], ry, c[1], c[3] or colour, S) end
		end
		if hovered(x, ry, w, rowH) then hoveredRow = i end
		if hovered(x, ry, w, rowH) and mouse.pressed then
			if state.selected == i and state.lastClick and getTime() - state.lastClick < 0.4 then
				activated = true
			end
			state.selected = i
			state.lastClick = getTime()
		end
	end
	popClip()
	return activated, hoveredRow
end

-- A word as the parts a line may break between: itself, or in Chinese and Japanese its characters
-- with the marks that belong to them (Korean has spaces). lineParts: gfx/LineBreak.h, one rule for
-- the menus, the tool windows, the chronicle and the help
function FE_BreakWord(word)
	if not string.find(word, "[\226-\239]") then return { word } end
	return lineParts(word)
end

-- Splits text into lines that fit a width (keeping its own line breaks)
local function wrapText(font, text, width)
	local lines = {}
	for paragraph in string.gmatch(text .. "\n", "(.-)\n") do
		local line = ""
		for word in string.gmatch(paragraph, "%S+") do
			local space = " "
			-- (Chinese and Japanese have no spaces: a line may end after any character, but none
			-- starts with a closing mark)
			for _, part in ipairs(FE_BreakWord(word)) do
				local try = (line == "") and part or (line .. space .. part)
				if textWidth(font, try, S) > width and line ~= "" then
					lines[#lines + 1] = line
					line = part
				else
					line = try
				end
				space = ""
			end
		end
		lines[#lines + 1] = line
	end
	return lines
end

-- An option's hover text (MenuOption::tip) in a box at the mouse, in lines, kept on the screen
function FE_Help.drawTip(text)
	local lines, tw = wrapText(FONT_LIST, text, L(560)), 0
	for _, line in ipairs(lines) do tw = math.max(tw, textWidth(FONT_LIST, line, S)) end
	local lh = fontHeight(FONT_LIST, S) + L(2)
	local th = #lines * lh
	local x = math.max(L(12), math.min(mouse.x + L(16), W - tw - L(12)))
	local y = mouse.y + L(24)
	if y + th > H - L(8) then y = mouse.y - th - L(12) end
	drawRect(x - L(8), y - L(6), tw + L(16), th + L(12), 0xF0101010)
	drawFrame(x - L(8), y - L(6), tw + L(16), th + L(12), 0xFF5A7A8C, 1)
	for k, line in ipairs(lines) do drawText(FONT_LIST, x, y + (k - 1) * lh, line, 0xFF9CE6F0, S) end
end

-- A one-line text entry; state = { text = "" }. The field clicked last gets the typing (the
-- first one drawn until then). Typed characters in `refused` are ignored. Returns whether Enter
-- was pressed in it.
local focusedField = nil
local function textField(state, x, y, w, h, refused, maxLength)
	panel(x, y, w, h)
	if hovered(x, y, w, h) and mouse.pressed then focusedField = state end
	if focusedField == nil then focusedField = state end
	local focused = focusedField == state and not mouse.blocked
	if focused then
		for ch in string.gmatch(getTypedText(), "[%z\1-\127\194-\244][\128-\191]*") do
			if not (refused and string.find(refused, ch, 1, true)) and #state.text < (maxLength or 64) then
				state.text = state.text .. ch
			end
		end
		if isKeyPressed("Backspace") then
			state.text = string.gsub(state.text, "[%z\1-\127\194-\244][\128-\191]*$", "")
		end
	end
	local th = fontHeight(FONT_TEXT, S)
	pushClip(x, y, w, h)
	local tx, ty = x + L(8), y + (h - th) / 2
	-- a password shows as stars
	local shown = state.text
	if state.masked then shown = string.gsub(state.text, "[%z\1-\127\194-\244][\128-\191]*", "*") end
	-- the end of a long text stays in view
	local tw = textWidth(FONT_TEXT, shown, S)
	if tw > w - L(20) then tx = x + w - L(12) - tw end
	drawText(FONT_TEXT, tx, ty, shown, YELLOW, S)
	-- state.hint: what goes in the field, greyed while it is empty
	if state.text == "" and state.hint then drawText(FONT_TEXT, tx + L(6), ty, state.hint, 0xFF9A8A78, S) end
	if focused and math.floor(getTime() * 2) % 2 == 0 then
		drawRect(tx + tw + L(1), ty + L(2), L(2), th - L(4), YELLOW)
	end
	popClip()
	return focused and (isKeyPressed("Return") or isKeyPressed("Keypad Enter"))
end

-- The lobby chat: the latest messages over an entry line; Enter sends
local chatInput = { text = "" }
local function chatPanel(x, y, w, h)
	panel(x, y, w, h)
	local lh = L(16)
	local inputH = L(30)
	local lines = {}
	for _, message in ipairs(getChat()) do
		for _, line in ipairs(wrapText(FONT_LIST, message, w - L(16))) do lines[#lines + 1] = line end
	end
	local rows = math.floor((h - inputH - L(12)) / lh)
	local first = math.max(1, #lines - rows + 1)
	for i = first, #lines do
		drawText(FONT_LIST, x + L(8), y + L(4) + (i - first) * lh, lines[i], 0xFFE6E6E6, S)
	end
	if textField(chatInput, x + L(4), y + h - inputH - L(4), w - L(8), inputH, nil, 120) and chatInput.text ~= "" then
		request("chat", chatInput.text)
		chatInput.text = ""
	end
end

local function title(text)
	centredText(FONT_TITLE, text, X(0), Y(10), W, L(50), WHITE)
end

---------------------------------------------------------------------------- Backgrounds

-- The 1024x768 background art fills the window at its own aspect ratio (cropping rather than
-- stretching); anchor: 0 = top, 0.5 = centre, 1 = bottom
local function coverRect(path, anchor)
	local iw, ih = imageSize(path)
	if iw == 0 then return 0, 0, W, H end
	local k = math.max(W / iw, H / ih)
	local w, h = iw * k, ih * k
	return (W - w) / 2, (H - h) * anchor, w, h
end

-- A seamless image scrolled sideways by offset (0..1 of its width), drawn in two pieces that
-- meet at the wrap: the menu sampler clamps, so texture coordinates past 1 would smear the
-- last column
local function scrolled(path, x, y, w, h, offset)
	local split = (1 - offset) * w
	drawImageUV(path, x, y, split, h, offset, 0, 1, 1)
	drawImageUV(path, x + split, y, w - split, h, 0, 0, offset, 1)
end

-- The front end's background: the sunset sky and the map scrolling slowly behind the army
local function sunsetBackground()
	local t = getTime()
	local x, y, w, h = coverRect(ART.sky, 0.5)
	scrolled(ART.sky, x, y, w, h, (t * 0.004) % 1)
	x, y, w, h = coverRect(ART.map, 0.5)
	scrolled(ART.map, x, y, w, h, (t * 0.008) % 1)
	x, y, w, h = coverRect(ART.army, 1)
	drawImage(ART.army, x, y, w, h)
end

local function seaBackground()
	local x, y, w, h = coverRect(ART.sea, 0.5)
	drawImage(ART.sea, x, y, w, h)
end

---------------------------------------------------------------------------- Screens

local Screens = {}
local stack = {}
local dialog = nil -- { text, buttons = { { label, action } } }
local openedThisFrame = false -- the Esc that opened the in-game menu must not close it again

local function push(name)
	local screen = Screens[name]
	if not screen then return end
	stack[#stack + 1] = name
	focusedField = nil
	if screen.open then screen.open() end
end

local function pop()
	stack[#stack] = nil
end

local function confirm(text, onYes)
	dialog = { text = text, buttons = {
		{ T("FRONT_END_DIALOG_BUTTON_YES"), function() dialog = nil; onYes() end },
		{ T("FRONT_END_DIALOG_BUTTON_NO"), function() dialog = nil end },
	} }
end

local function drawDialog()
	local n = #dialog.buttons
	-- buttons as wide as their labels need; the dialog wide enough for 40 between them and 70 at
	-- its sides (the buttons' rims stand out of their box, and the gold frame is thick)
	local bw, bh = L(170), L(36)
	for _, b in ipairs(dialog.buttons) do bw = math.max(bw, textWidth(FONT_BUTTON, b[1], S) + L(44)) end
	local between, side = L(40), L(70)
	local w, h = math.max(L(440), n * bw + (n - 1) * between + 2 * side), L(240)
	local x, y = (W - w) / 2, (H - h) / 2
	drawRect(0, 0, W, H, 0x66000000)
	goldFrame(x, y, w, h)
	-- the text, wrapped at spaces, its own line breaks kept
	local lines = wrapText(FONT_TEXT, dialog.text, w - L(120))
	-- centred up and down in the space between the frame and the button row
	local lh = fontHeight(FONT_TEXT, S)
	local top, bottom = y + L(20), y + h - L(80)
	local ty = top + math.max(0, (bottom - top - #lines * lh) / 2)
	for i, l in ipairs(lines) do
		centredText(FONT_TEXT, l, x, ty + (i - 1) * lh, w, lh, 0xFF9CE6F0)
	end
	-- (the row centred: a wider dialog for its text spreads the buttons no further apart)
	local bx = x + (w - n * bw - (n - 1) * between) / 2
	for i, b in ipairs(dialog.buttons) do
		if button(b[1], bx + (i - 1) * (bw + between), y + h - L(80), bw, bh) then
			b[2]()
			return
		end
	end
end

-- A centred column of buttons: items = { { text or key, action, enabled } }. The column keeps
-- the original's spacing (74 pixels) and tightens it when more entries must fit.
local function buttonColumn(items, top, bottom)
	local bw, bh = L(203), L(38)
	local n = #items
	local pitch = L(74.25)
	if n > 1 then pitch = math.min(pitch, (bottom - top - bh) / (n - 1)) end
	for i, item in ipairs(items) do
		local enabled = item.enabled
		if type(enabled) == "function" then enabled = enabled() end
		if enabled == nil then enabled = true end
		local text = item.text or T(item.key)
		if button(text, X(960 - 101.5), top + (i - 1) * pitch, bw, bh, enabled) and item.action then
			item.action()
		end
	end
end

-- Main menu ---------------------------------------------------------------------------

MainMenuItems = {
	{ key = "FRONT_END_MAIN_MENU_LOAD_GAME", action = function() push("load") end },
	{ key = "FRONT_END_MAIN_MENU_CAMPAIGN", action = function() push("campaign") end },
	{ key = "FRONT_END_MAIN_MENU_SKIRMISH", action = function() push("skirmish") end },
	{ key = "FRONT_END_MAIN_MENU_MULTIPLAYER", action = function() push("multiplayer") end },
	{ key = "FRONT_END_MAIN_MENU_TUTORIAL", action = function() push("tutorial") end },
	{ key = "FRONT_END_MAIN_MENU_OPTIONS", action = function() push("options") end },
	FE_Texts{ text = trk("menu.mods", "Mods"), action = function() push("mods") end },
	-- wkbai's own: the Map Editor and the AI General Editor behind one button, and the help
	FE_Texts{ text = trk("menu.editors", "Editors"), action = function() push("editors") end },
	FE_Texts{ text = trk("menu.help", "Help"), action = function() openHelp("ui/frontend/main") end },
	{ key = "FRONT_END_MAIN_MENU_CREDITS", action = function() push("credits") end },
	-- (the original asks first)
	{ key = "FRONT_END_MAIN_MENU_EXIT", action = function() confirm(T("FRONT_END_EXIT_ARE_YOU_SURE"), function() request("quit") end) end },
}

Screens.main = {
	background = sunsetBackground,
	draw = function()
		-- the logo at its own aspect ratio; about the size of the original's (which stretches it)
		local k = 1.6
		drawImage(ART.logo, X(960 - 500 * k), Y(40), L(1000 * k), L(264 * k))
		buttonColumn(MainMenuItems, Y(377), Y(1010))
		drawText(FONT_LIST, W - L(100), H - L(26), "wkbai", WHITE, S)
		-- the language in its own name, for who can't read the present one (Options > System)
		local language, languages = getLanguage()
		if languages > 1 and button(language, L(20), H - L(46), L(200), L(28), nil, nil, "option/language") then FE_Open("options.system") end
		FE_Updates.frame()
	end,
}

-- The update check (wkbai/UpdateCheck.h): the question at the start, and the note in the main menu
-- when a newer wkbai is out (globals: the file's main chunk is at Lua's limit of 200 locals)
FE_Updates = { later = false }
function FE_Updates.frame()
	if dialog then return end
	if not FE_Updates.later and updateQuestion() then push("updates") return end
	local news = updateNews()
	if not news then return end
	local w = L(440)
	local x, y = X(960 + 150), Y(440)
	local lh = fontHeight(FONT_TEXT, S)
	local lines = wrapText(FONT_TEXT, tr("update.available", "wkbai {version} is available", { version = news.version }), w - L(50))
	if news.otherNet then
		lines[#lines + 1] = ""
		for _, line in ipairs(wrapText(FONT_TEXT, tr("update.other-net", "It can't play online with older versions: everyone in a game needs it."), w - L(50))) do lines[#lines + 1] = line end
	end
	local buttons = {}
	if news.nexus then buttons[#buttons + 1] = { tr("update.open-nexus", "Open the Nexus page"), function() openUpdatePage(true) end } end
	if news.github then buttons[#buttons + 1] = { tr("update.open-github", "Open the GitHub page"), function() openUpdatePage(false) end } end
	buttons[#buttons + 1] = { tr("update.skip", "Skip this version"), skipUpdate }
	local bh, pitch = L(34), L(46)
	panel(x, y, w, L(20) + #lines * lh + L(16) + #buttons * pitch + L(8), true)
	for i, line in ipairs(lines) do centredText(FONT_TEXT, line, x, y + L(20) + (i - 1) * lh, w, lh, WHITE) end
	for i, b in ipairs(buttons) do
		if button(b[1], x + L(50), y + L(20) + #lines * lh + L(16) + (i - 1) * pitch, w - L(100), bh) then b[2]() return end
	end
end

-- (Esc: asked again at the next start)
Screens.updates = {
	background = sunsetBackground,
	help = "main",
	onEscape = function() FE_Updates.later = true; pop() end,
	draw = function()
		title(tr("update.title", "New versions"))
		local w = L(760)
		local x, y = (W - w) / 2, Y(260)
		local lh = fontHeight(FONT_TEXT, S)
		local lines = wrapText(FONT_TEXT, tr("update.question", "Should wkbai look for new versions once a day?\n\nIt then reads one small file from GitHub, which sees your IP address, as with any web page. Nothing else about you is sent, and nothing is downloaded or installed: when a new version is out, the main menu tells you.\n\nYou can change this at any time in the options, under System."), w - L(80))
		local h = L(30) + #lines * lh + L(30) + L(44) + L(34)
		panel(x, y, w, h, true)
		for i, line in ipairs(lines) do centredText(FONT_TEXT, line, x, y + L(30) + (i - 1) * lh, w, lh, WHITE) end
		local bw, by = L(280), y + h - L(34) - L(44)
		local answer
		if button(tr("update.yes", "Yes, once a day"), W / 2 - bw - L(20), by, bw, L(44)) then answer = true end
		if button(tr("update.no", "No"), W / 2 + L(20), by, bw, L(44)) then answer = false end
		if answer ~= nil then answerUpdateQuestion(answer); pop() end
	end,
}

-- The first start on a system whose language wkbai has no complete translation for: which one?
-- (FE_Frame opens it before the main menu; Loc::QuestionDue). Esc doesn't answer it.
Screens.language = {
	background = sunsetBackground,
	help = "main",
	onEscape = function() end,
	draw = function()
		local list = languageQuestion()
		if not list then pop() return end
		title(tr("language.title", "Choose the language"))
		-- (in columns of ten, on a dark panel: the sky behind is as bright as the texts)
		local columns = math.ceil(#list / 10)
		local bw, bh, pitch = L(280), L(44), L(80)
		local pw = math.max(columns * L(330) + L(40), L(560))
		panel((W - pw) / 2, Y(76), pw, Y(170) - Y(76) + (math.min(#list, 10) - 1) * pitch + bh + L(44), true)
		centredText(FONT_TEXT, tr("language.later", "You can change it at any time in the options."), X(0), Y(100), W, L(30), WHITE)
		for i, l in ipairs(list) do
			local column, row = math.floor((i - 1) / 10), (i - 1) % 10
			local x = W / 2 + (column - columns / 2) * L(330) + L(25)
			local y = Y(170) + row * pitch
			if button(l.name, x, y, bw, bh) then
				chooseLanguage(l.code)
				pop()
				return
			end
			if not l.complete then
				centredText(FONT_LIST, tr("language.not-complete", "Not complete: parts are in English"), x, y + bh + L(2), bw, L(20), WHITE)
			end
		end
	end,
}

-- Editors ------------------------------------------------------------------------------
-- wkbai's own: the main menu's Editors button, as the Tutorial screen (a global: the file's main
-- chunk is at Lua's limit of 200 locals)

EditorsItems = {
	FE_Texts{ text = trk("menu.map-editor", "Map Editor"), action = function() push("editlevels") end },
	{ key = "FRONT_END_OPTIONS_GENERAL_CREATION", action = function() push("generaleditor") end },
}

Screens.editors = {
	background = sunsetBackground,
	draw = function()
		title(tr("menu.editors", "Editors"))
		buttonColumn(EditorsItems, Y(292), Y(412))
		if button(T("FRONT_END_BUTTON_BACK"), X(960 - 101.5), Y(832), L(203), L(38)) then pop() end
	end,
}

-- Tutorial -----------------------------------------------------------------------------
-- As the original's IDD_ADDON_TUTORIAL: the interactive tutorial and the four lessons, each a level

local TutorialItems = {
	{ key = "FRONT_END_TUTORIAL_INTERACTIVE", action = function() request("start", "Interactive Tutorial.lvl") end },
	{ key = "FRONT_END_TUTORIAL_1", action = function() request("start", "Basic Economy.lvl") end },
	{ key = "FRONT_END_TUTORIAL_2", action = function() request("start", "Advanced Economy.lvl") end },
	{ key = "FRONT_END_TUTORIAL_3", action = function() request("start", "Basic Military.lvl") end },
	{ key = "FRONT_END_TUTORIAL_4", action = function() request("start", "Advanced Military.lvl") end },
}

Screens.tutorial = {
	background = sunsetBackground,
	draw = function()
		title(T("FRONT_END_TUTORIAL_TITLE"))
		-- the original's places (of 640 x 480): the buttons from 130 to 290, Back at 370
		buttonColumn(TutorialItems, Y(292), Y(652))
		FE_StartPausedSwitch(X(960 - 101.5), Y(735), L(44))
		if button(T("FRONT_END_BUTTON_BACK"), X(960 - 101.5), Y(832), L(203), L(38)) then pop() end
	end,
}

-- Mods ---------------------------------------------------------------------------------
-- The mod manager: archives next to data.bcp, the game folder's data\ and the mod folders in
-- "mods" (file.h). Each can be switched on or off and moved; moving one sets the player's own
-- load order (a mod further down overrides the ones above), "Original order" goes back to the
-- original's rule (each file from wherever it is newest). Apply remounts the files.
local modsState = { list = {}, custom = false, dirty = false, scroll = 0 }

local function openMods()
	modsState.list = {}
	for i, m in ipairs(getMods()) do modsState.list[i] = m end
	modsState.custom = isCustomModOrder()
	modsState.dirty = false
	modsState.scroll = 0
end

Screens.mods = {
	background = sunsetBackground,
	open = openMods,
	draw = function()
		title(tr("menu.mods", "Mods"))
		local px, py, pw, ph = X(90), Y(100), L(1740), L(880)
		panel(px, py, pw, ph, true)
		local list = modsState.list
		drawText(FONT_LIST, px + L(20), py + L(14), modsState.custom
			and tr("fe.your-own-load-order-a-mod-further-down", "Your own load order: a mod further down overrides the ones above it.")
			or tr("fe.original-order-each-file-comes-from", "Original order: each file comes from whichever archive or folder has the newest copy. Move a mod to set your own order."), GREY, S)
		drawText(FONT_LIST, px + L(20), py + L(40), tr("fe.data-bcp-the-game-always-loaded-first", "data.bcp (the game, always loaded first)"), GREY, S)
		local rowH = L(56)
		local top = py + L(70)
		local rows = math.floor((ph - L(90)) / rowH)
		if hovered(px, py, pw, ph) and mouse.wheel ~= 0 then modsState.scroll = modsState.scroll - mouse.wheel end
		modsState.scroll = math.max(0, math.min(modsState.scroll, math.max(0, #list - rows)))
		for r = 1, rows do
			local i = modsState.scroll + r
			local m = list[i]
			if not m then break end
			local ry = top + (r - 1) * rowH
			if button(m.enabled and T("FRONT_END_BUTTON_ON") or T("FRONT_END_BUTTON_OFF"), px + L(20), ry + L(4), L(140), L(34), nil, nil, FE_Help.idsFor(nil, "on-off")) then
				m.enabled = not m.enabled
				modsState.dirty = true
			end
			if button(tr("fe.up", "Up"), px + L(170), ry + L(4), L(90), L(34), i > 1) then
				list[i], list[i - 1] = list[i - 1], list[i]
				modsState.custom, modsState.dirty = true, true
			end
			if button(tr("fe.down", "Down"), px + L(270), ry + L(4), L(90), L(34), i < #list) then
				list[i], list[i + 1] = list[i + 1], list[i]
				modsState.custom, modsState.dirty = true, true
			end
			local name = m.name .. ((m.version ~= "") and ("  " .. m.version) or "")
			drawText(FONT_BUTTON, px + L(380), ry + L(2), name, m.enabled and WHITE or GREY, S)
			local detail = (m.problem ~= "" and m.enabled) and m.problem or (m.description ~= "" and m.description or m.kind)
			if (m.campaigns or "") ~= "" and not (m.problem ~= "" and m.enabled) then detail = detail .. "  " .. tr("fe.campaigns-names", "(campaigns: {names})", { names = m.campaigns }) end
			drawText(FONT_LIST, px + L(380), ry + L(30), detail, (m.problem ~= "" and m.enabled) and 0xFF6060FF or GREY, S)
		end
		if #list == 0 then
			drawText(FONT_LIST, px + L(20), top, tr("fe.no-mods-found-put-bcp-archives-into-the", "No mods found. Put .bcp archives into the game folder, or mod folders into \"mods\"."), YELLOW, S)
		end
		if #list > rows then
			drawText(FONT_LIST, px + pw - L(260), py + ph - L(22), tr("fe.scroll-for-more-mods", "Scroll for more mods"), GREY, S)
		end
		if button(tr("fe.apply", "Apply"), X(620), Y(1022), L(210), L(26), modsState.dirty) then
			local out = {}
			for i, m in ipairs(list) do out[i] = { id = m.id, enabled = m.enabled } end
			applyMods(out, modsState.custom)
			openMods()
		end
		if button(tr("fe.original-order", "Original order"), X(855), Y(1022), L(210), L(26), modsState.custom) then
			modsState.custom, modsState.dirty = false, true
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(1090), Y(1022), L(210), L(26)) or isKeyPressed("Escape") then pop() end
	end,
}

-- Credits ------------------------------------------------------------------------------
-- The original's credits (built in its exe: the role titles from Language.txt, the names in the
-- code), scrolling up as there, then wkbre2's. Entries: { "heading" | "role" | "name" | "note", text or key }
local function C(kind, text) return FE_Texts{ kind, text } end
local CREDITS = {
	C("heading", "FRONT_END_CREDITS_BLACK_CACTUS"),
	C("role", "FRONT_END_CREDITS_CREATIVE_DIRECTOR"), C("name", "Jamie Thomson"),
	C("role", "FRONT_END_CREDITS_PROJECT_MANAGER_DESIGNER"), C("name", "Steve Bristow"),
	C("role", "FRONT_END_CREDITS_LEAD_DESIGNER"), C("name", "Charlie Bewsher"),
	C("role", "FRONT_END_CREDITS_CAMPAIGN_VALHALLA_DESIGNER"), C("name", "Andy Trowers"),
	C("role", "FRONT_END_CREDITS_AI_DESIGN"), C("name", "Mike West"),
	C("role", "FRONT_END_CREDITS_ADDITIONAL_DESIGN"), C("name", "Nick Ricks"),
	C("role", "FRONT_END_CREDITS_LEAD_ARTIST"), C("name", "Mark Tatham"),
	C("role", "FRONT_END_CREDITS_SENIOR_ARTIST"), C("name", "Chi Chan"),
	C("role", "FRONT_END_CREDITS_SENIOR_ARTIST"), C("name", "Julia Wren"),
	C("role", "FRONT_END_CREDITS_ARTIST"), C("name", "Nick Thomas"),
	C("role", "FRONT_END_CREDITS_LEAD_PROGRAMMER"), C("name", "Paul Carroll"),
	C("role", "FRONT_END_CREDITS_SENIOR_PROGRAMMER"), C("name", "Alex Dowdeswell"),
	C("role", "FRONT_END_CREDITS_ENGINE_PROGRAMMER"), C("name", "Matt Curran"),
	C("role", "FRONT_END_CREDITS_SENIOR_PROGRAMMER_HARDWARE"), C("name", "Pete Howarth"),
	C("role", "FRONT_END_CREDITS_SENIOR_PROGRAMMER"), C("name", "Scott Davis"),
	C("role", "FRONT_END_CREDITS_SENIOR_PROGRAMMER"), C("name", "Jim Blackler"),
	C("role", "FRONT_END_CREDITS_PROGRAMMER"), C("name", "Bob Kang"),
	C("role", "FRONT_END_CREDITS_INTERNAL_QA"), C("name", "George Addo"),
	C("role", "FRONT_END_CREDITS_MARKETING_AND_PROMOTIONS"), C("name", "Dawn Pinkney"),
	C("role", "FRONT_END_CREDITS_COMMERCIAL_DIRECTOR"), C("name", "Ian Turnbull"),
	C("role", "FRONT_END_CREDITS_MANAGING_DIRECTOR"), C("name", "David Bailey"),
	C("heading", "FRONT_END_CREDITS_EMPIRE"),
	C("role", "FRONT_END_CREDITS_PRODUCER"), C("name", "Iain Hancock"),
	C("role", "FRONT_END_CREDITS_QA_MANAGER"), C("name", "Dave Cleaveley"),
	C("role", "FRONT_END_CREDITS_LEAD_TESTER"), C("name", "Phil Octave"),
	C("role", "FRONT_END_CREDITS_ASSISTANT_LEAD"), C("name", "Richard Naughten"), C("name", "Chris Matlub"),
	C("role", "FRONT_END_CREDITS_QA"), C("name", "Gareth West"), C("name", "Mark Jones"), C("name", "Ryan Kalis"),
	C("name", "Darren T Bennett"), C("name", "Vernon Richards"), C("name", "Olivier Banal"),
	C("role", "FRONT_END_CREDITS_LOCALISATION_MANAGER"), C("name", "Jayshree Mistry"),
	C("role", "FRONT_END_CREDITS_INSTALLER_PROGRAMMING"), C("name", "Dan Clarke"),
	C("role", "FRONT_END_CREDITS_ADDITIONAL_ARTWORK"), C("name", "Ben Willsher"), C("name", "Steve Packer"), C("name", "Dave Swan"),
	C("role", "FRONT_END_CREDITS_MUSIC_SPEECH_SFX"), C("name", "Earcom Ltd., Paul Weir"),
	C("note", "This product contains software technology licensed from GameSpy Industries, Inc. (c) 1999-2003 GameSpy Industries, Inc. GameSpy and the \"Powered by GameSpy\" design are trademarks of GameSpy Industries, Inc. All rights reserved."),
	C("heading", "wkbai"),
	C("role", trk("credits.developed-with-ai-and-reverse-engineering", "Developed with AI and reverse engineering")), C("name", "TobiWahnKenobi"),
	C("role", trk("credits.based-on-wkbre2-the-engine-reimplementation", "Based on wkbre2, the engine reimplementation by")), C("name", "AdrienTD"),
	C("note", trk("credits.wkbai-is-an-independent-fan-project-in-no", "wkbai is an independent fan project, in no way affiliated with or endorsed by Black Cactus or the rights holders of Warrior Kings, nor by wkbre2 or AdrienTD.")),
}

local creditsState = { start = 0 }
Screens.credits = {
	background = sunsetBackground,
	open = function() creditsState.start = getTime() end,
	draw = function()
		title(T("FRONT_END_CREDITS_TITLE"))
		local top, bottom = Y(80), Y(1010)
		-- a dark column behind the text, readable over the bright sky
		drawRect(X(560), top, L(800), bottom - top, 0xA0000000)
		drawFrame(X(560), top, L(800), bottom - top, PANEL_BORDER, L(2))
		pushClip(0, top, W, bottom - top)
		-- from below the window upwards, 50 pixels (of 1080) a second, then again
		local speed = L(50)
		local y = bottom - (getTime() - creditsState.start) * speed
		local function line(font, text, colour, gap)
			for _, l in ipairs(wrapText(font, text, L(1200))) do
				local h = fontHeight(font, S)
				if y + h > top and y < bottom then centredText(font, l, 0, y, W, h, colour) end
				y = y + h
			end
			y = y + (gap or 0)
		end
		for i, entry in ipairs(CREDITS) do
			local kind, text = entry[1], entry[2]
			local resolved = string.match(text, "^FRONT_END_") and T(text) or text
			if kind == "heading" then
				if i > 1 then y = y + L(60) end
				line(FONT_TITLE, resolved, 0xFF9CE6F0, L(30))
			elseif kind == "role" then
				y = y + L(18)
				line(FONT_LIST, resolved, YELLOW, L(4))
			elseif kind == "name" then
				line(FONT_TEXT, resolved, WHITE)
			else
				y = y + L(60)
				line(FONT_LIST, resolved, GREY)
			end
		end
		popClip()
		if y < top then creditsState.start = getTime() end
		if button(T("FRONT_END_BUTTON_BACK"), X(869), Y(1032), L(182), L(24)) then pop() end
	end,
}

-- Load Game ----------------------------------------------------------------------------

local function savesOfType(ext)
	local list = {}
	for _, name in ipairs(getSaveGames()) do
		if string.lower(string.sub(name, -#ext)) == ext then list[#list + 1] = name end
	end
	return list
end

local function stripExtension(name) return (string.gsub(name, "%.[^%.]*$", "")) end

-- a recording's length, "1:05:09" or "25:40"
local function lengthText(seconds)
	local s = math.floor(seconds + 0.5)
	if s >= 3600 then return string.format("%d:%02d:%02d", s // 3600, s // 60 % 60, s % 60) end
	return string.format("%d:%02d", s // 60, s % 60)
end

-- the Replays tab's columns: name, map, when recorded, length (x from the row's left)
local REPLAY_COLUMNS = { FE_Texts{ trk("replays.name", "Name"), 0 }, FE_Texts{ trk("replays.map", "Map"), 640 }, FE_Texts{ trk("replays.recorded", "Recorded"), 1160 }, FE_Texts{ trk("replays.length", "Length"), 1440 } }

local loadState = { selected = 0, scroll = 0, tab = 1 }
local renameState = { text = "" }
Screens.load = {
	background = sunsetBackground,
	open = function() loadState.selected = 0; loadState.scroll = 0; loadState.renaming = nil end,
	onEscape = function()
		if loadState.renaming then loadState.renaming = nil else pop() end
	end,
	draw = function()
		title(T("FRONT_END_LOAD_GAME_TITLE"))
		-- while renaming, the screen below gets no clicks
		local blocked = mouse.blocked
		if loadState.renaming then mouse.blocked = true end
		-- saved games are not sorted by mode yet: all are under Skirmish
		local before = loadState.tab
		loadState.tab = tabs({ T("FRONT_END_LOAD_GAME_SKIRMISH"), T("FRONT_END_LOAD_GAME_CAMPAIGN"), T("FRONT_END_LOAD_GAME_MULTIPLAYER"), tr("fe.replays", "Replays") },
			loadState.tab, X(90), Y(70), L(30), { true, false, false, true })
		if loadState.tab ~= before then loadState.selected = 0; loadState.scroll = 0 end
		-- the Replays tab: the recorded games (wkbre2's own), with their map, date and length
		local replays = loadState.tab == 4
		local saves, names, recordings = {}, {}, {}
		if replays then
			recordings = getRecordings()
			for i, r in ipairs(recordings) do
				saves[i] = r.folder
				names[i] = { r.name, YELLOW, columns = { { FE_Help.mapName(r.map), L(REPLAY_COLUMNS[2][2]), WHITE },
					{ r.date, L(REPLAY_COLUMNS[3][2]), GREY }, { lengthText(r.length), L(REPLAY_COLUMNS[4][2]), WHITE } } }
			end
		else
			saves = savesOfType(".sav")
			for i, s in ipairs(saves) do names[i] = stripExtension(s) end
		end
		panel(X(90), Y(100), L(1740), L(910))
		local activated
		if replays then
			for _, c in ipairs(REPLAY_COLUMNS) do drawText(FONT_LIST, X(100) + L(c[2]), Y(108), c[1], GREY, S) end
			drawRect(X(96), Y(126), L(1728), L(1), PANEL_BORDER)
			activated = listBox(loadState, names, X(92), Y(128), L(1736), L(878), FE_Help.idsFor(nil, "list"))
		else
			activated = listBox(loadState, names, X(92), Y(104), L(1736), L(902), FE_Help.idsFor(nil, "list"))
		end
		local chosen = saves[loadState.selected]
		if button(T("FRONT_END_BUTTON_LOAD"), X(735), Y(1022), L(141), L(24), chosen ~= nil) or (activated and chosen) then
			request(replays and "replay" or "start", chosen)
		end
		if replays and button(tr("fe.rename", "Rename"), X(580), Y(1022), L(141), L(24), chosen ~= nil) then
			loadState.renaming = chosen
			renameState.text = recordings[loadState.selected].name
		end
		if loadState.testRename and recordings[1] then
			loadState.selected, loadState.renaming = 1, saves[1]
			renameState.text = loadState.testRename[1]
		end
		-- Delete: only the player's own saves (saved\Save_Games), after the original's question
		if button(T("DIALOG_BUTTON_DELETE"), X(890), Y(1022), L(141), L(24), not replays and chosen ~= nil and isUserSave(chosen)) then
			local name = chosen
			confirm(string.format(T("FRONT_END_DELETE_ARE_YOU_SURE"), stripExtension(name)), function()
				request("delete_save", name)
				loadState.selected = 0
			end)
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(1045), Y(1022), L(141), L(24)) then pop() end
		FE_StartPausedSwitch(X(1240), Y(1014), L(40))
		mouse.blocked = blocked

		-- the rename dialog: the recording's own name (its folder stays as it is)
		if loadState.renaming then
			local w, h = L(720), L(270)
			local x, y = X(960) - w / 2, (H - h) / 2
			drawRect(0, 0, W, H, DIM)
			goldFrame(x, y, w, h)
			centredText(FONT_BUTTON, tr("fe.rename-the-replay", "Rename the replay"), x, y + L(44), w, L(30), WHITE)
			local entered = textField(renameState, x + L(50), y + L(100), w - L(100), L(32), nil, 80)
			local name = string.match(renameState.text, "^%s*(.-)%s*$")
			local confirmed = loadState.testRename and loadState.testRename[2]
			loadState.testRename = nil
			if button(T("FRONT_END_BUTTON_OK"), X(960) - L(150), y + h - L(70), L(141), L(26), name ~= "") or ((entered or confirmed) and name ~= "") then
				renameRecording(loadState.renaming, name)
				loadState.renaming = nil
			elseif button(T("FRONT_END_BUTTON_CANCEL"), X(960) + L(9), y + h - L(70), L(141), L(26)) then
				loadState.renaming = nil
			end
		end
	end,
}

-- Save Game As (in game) ----------------------------------------------------------------

-- A short message over the screen ("Game saved successfully"), for a few seconds
local notice = nil

-- what a file name can't have
local FILE_NAME_REFUSED = "\\/:*?\"<>|"

local saveState = { selected = 0, scroll = 0, text = "" }
Screens.save = {
	open = function()
		saveState.selected = 0
		saveState.scroll = 0
		saveState.text = getCurrentSave()
		saveState.pending = nil
	end,
	draw = function()
		local w, h = L(720), L(640)
		local x, y = X(960) - w / 2, (H - h) / 2
		goldFrame(x, y, w, h)
		centredText(FONT_BUTTON, T("FRONT_END_MAIN_MENU_SAVE_GAME_AS"), x, y + L(30), w, L(30), WHITE)
		-- the existing save games: picking one fills in its name (to overwrite it)
		local saves = savesOfType(".sav")
		local names = {}
		for i, sv in ipairs(saves) do names[i] = stripExtension(sv) end
		local before = saveState.selected
		local lx, ly, lw, lh = x + L(50), y + L(75), w - L(100), L(380)
		panel(lx, ly, lw, lh)
		local activated = listBox(saveState, names, lx + L(2), ly + L(2), lw - L(4), lh - L(4), FE_Help.idsFor(nil, "list"))
		if saveState.selected ~= before and names[saveState.selected] then saveState.text = names[saveState.selected] end
		drawText(FONT_TEXT, lx, ly + lh + L(16), T("FRONT_END_SAVE_GAME_FILENAME"), WHITE, S)
		local entered = textField(saveState, lx, ly + lh + L(44), lw, L(32), FILE_NAME_REFUSED)
		local name = string.match(saveState.text, "^%s*(.-)%s*$")
		local valid = name ~= "" and not string.match(name, "^%.+$")
		local save = button(T("FRONT_END_BUTTON_SAVE"), X(960) - L(150), y + h - L(70), L(141), L(26), valid)
		if (save or entered or activated) and valid and not dialog then
			local exists = false
			for _, n in ipairs(names) do if string.lower(n) == string.lower(name) then exists = true end end
			if exists then
				confirm(string.format(T("FRONT_END_SAVE_GAME_OVERWRITE"), name), function() request("save", name) end)
			else
				request("save", name)
			end
			saveState.pending = name
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(960) + L(9), y + h - L(70), L(141), L(26)) then pop() end
	end,
}

-- The program's answer to a "save" request
function FE_Saved(ok, name)
	notice = { text = ok and T("GAME_SAVED_SUCCESSFULLY") or tr("fe.could-not-save-name", "Could not save \"{name}\"", { name = name }), until_ = getTime() + 2.5 }
	-- back to the in-game menu once saved
	if ok and stack[#stack] == "save" then pop() end
end

-- Skirmish -----------------------------------------------------------------------------

local levelState = { selected = 1, scroll = 0 }
-- Levels that are no skirmish maps: the tutorials and Warrior Kings' story campaign (their
-- scripts run in campaign mode only, from the Tutorial and Campaign screens)
local function isStoryLevel(level)
	local base = string.lower(stripExtension(level))
	return base == "interactive tutorial" or base == "basic economy" or base == "advanced economy"
		or base == "basic military" or base == "advanced military" or base == "prologue"
		or string.match(base, "^level %d+ %- ") ~= nil
end

-- An original map's name in the player's language, from its file's name or its title in a list
-- ("2 Player 4 Peaks" or "4 Peaks (2)" -> TWO_PLAYERS_FOUR_PEAKS); in English, and for any other
-- map, as it is
function FE_Help.mapName(shown)
	local _, _, _, _, code = getLanguage()
	if code == "en" then return shown end
	local players, name = string.match(shown, "^(%d+) Player (.+)$")
	if not players then name, players = string.match(shown, "^(.+) %((%d+)%)$") end
	local COUNTS = { "ONE", "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT" }
	if not players or not COUNTS[tonumber(players)] then return shown end
	name = string.gsub(name, "^%d+", function(n) return COUNTS[tonumber(n)] end)
	local key = COUNTS[tonumber(players)] .. "_PLAYERS_" .. string.gsub(string.gsub(string.upper(name), "'", ""), " ", "_")
	if key == "FOUR_PLAYERS_FOUR_ISLANDS" then key = "FOUR_PLAYERS_FOUR_ISLES" end
	local translated = getText(key)
	return translated ~= key and translated ~= "" and translated or shown
end

-- A level as the skirmish list names it: "2 Player 4 Peaks.lvl" -> "4 Peaks (2)",
-- "CH2_Angland_Multi.lvl" -> "Angland (3)" (FRONT_END_CAMPAIGN_MAP_Angland), others as they are
local function levelDisplayName(level)
	local base = stripExtension(level or "")
	local players, name = string.match(base, "^(%d+) Player (.+)$")
	if players then return name .. " (" .. players .. ")" end
	local province = string.match(base, "^[Cc][Hh]2_(.-)_[Mm]ulti$") or string.match(base, "^[Cc][Hh]2_(.+)$")
	if province then
		local key = "FRONT_END_CAMPAIGN_MAP_" .. province
		local shown = T(key)
		if shown ~= key and shown ~= "" then return shown end
		return province
	end
	return base
end

-- The skirmish maps ("2 Player 4 Peaks.lvl"), shown as the original does: "4 Peaks (2)";
-- filter: only the maps for that many players (0: all). The Kingmaker provinces follow under
-- the original's skirmish names (FRONT_END_CAMPAIGN_MAP_<Province>: "Akaia (5)"), as their
-- _Multi level where there is one (CH2_Angland_Multi.lvl, as WKB.exe unlocks them,
-- 0x6f0d20). Levels named otherwise (the map editor's) come last, under their own name, when
-- not filtered.
local function levelList(filter)
	local levels, names = {}, {}
	local provinces, others = {}, {}
	local all = savesOfType(".lvl")
	-- wkbai's map folders (Maps\\<name>.wkbai): with the levels named otherwise, under their name
	for _, m in ipairs(savesOfType(".wkbai")) do all[#all + 1] = m end
	local have = {}
	for _, l in ipairs(all) do have[string.lower(l)] = true end
	-- a map folder replaces the level of the same name ("New map of another size" makes a level,
	-- Save map then a folder of that name): the level is not listed twice
	local folders = {}
	for _, l in ipairs(all) do
		if string.lower(string.sub(l, -6)) == ".wkbai" then
			folders[string.lower(stripExtension(string.match(l, "([^\\/]+)$") or l))] = true
		end
	end
	local function wanted(players) return not filter or filter == 0 or tonumber(players) == filter end
	for _, l in ipairs(all) do
		local base = stripExtension(l)
		if string.lower(string.sub(l, -4)) == ".lvl" and folders[string.lower(string.match(base, "([^\\/]+)$") or base)] then
			goto continue
		end
		-- (a map folder may come with its folder, "Maps\\2 Player X.wkbai")
		local players, name = string.match(string.match(base, "([^\\/]+)$") or base, "^(%d+) Player (.+)$")
		local province = string.match(base, "^[Cc][Hh]2_(.-)_[Mm]ulti$") or string.match(base, "^[Cc][Hh]2_(.+)$")
		if string.lower(string.sub(l, -6)) == ".wkbai" and not players then
			if not filter or filter == 0 then others[#others + 1] = l end
		elseif players then
			if wanted(players) then
				levels[#levels + 1] = l
				names[#names + 1] = FE_Help.mapName(name .. " (" .. players .. ")")
			end
		elseif province then
			local isMulti = string.match(base, "_[Mm]ulti$") ~= nil
			-- the plain province level only when it has no _Multi variant
			if isMulti or not have[string.lower("CH2_" .. province .. "_Multi.lvl")] then
				local shown = levelDisplayName(l)
				local count = string.match(shown, "%((%d+)%)%s*$")
				if not count or wanted(count) then
					provinces[#provinces + 1] = { level = l, name = shown }
				end
			end
		elseif not isStoryLevel(l) and (not filter or filter == 0) then
			others[#others + 1] = l
		end
		::continue::
	end
	table.sort(provinces, function(a, b) return a.name < b.name end)
	for _, p in ipairs(provinces) do
		levels[#levels + 1] = p.level
		names[#names + 1] = p.name
	end
	for _, l in ipairs(others) do
		levels[#levels + 1] = l
		names[#names + 1] = stripExtension(l)
	end
	return levels, names
end

local function levelPicker(x, y, w, h, filter)
	x, y, w, h = x or X(20), y or Y(80), w or L(1880), h or L(920)
	local levels, names = levelList(filter)
	panel(x, y, w, h)
	local before = levelState.selected
	local activated = listBox(levelState, names, x + L(2), y + L(4), w - L(4), h - L(8), FE_Help.idsFor(nil, "list") .. "|" .. FE_Help.idsFor(nil, "maps"))
	local chosen = levels[levelState.selected]
	if chosen and levelState.selected ~= before then request("select_level", chosen) end
	return chosen, activated
end

-- Map Editor ---------------------------------------------------------------------------
-- A level to edit: it opens paused with the map editor (interface/MapEditor.cpp), which saves
-- the result as a new map and level in the user folder (listed here and in Skirmish then)
Screens.editlevels = {
	background = sunsetBackground,
	open = function() levelState.selected, levelState.scroll = 1, 0 end,
	draw = function()
		title(tr("menu.map-editor", "Map Editor"))
		local chosen, activated = levelPicker(X(20), Y(80), L(1880), L(920), 0)
		if button(tr("fe.edit", "Edit"), X(770), Y(1032), L(182), L(24), chosen ~= nil) or (activated and chosen) then
			request("edit_level", chosen)
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(970), Y(1032), L(182), L(24)) or isKeyPressed("Escape") then pop() end
	end,
}

-- The player colours (index 1 ... 8, as the game's) and their swatches
local COLOURS = { "Blue", "Yellow", "Red", "Green", "Purple", "Orange", "Light_Blue", "Brown" }
local function colourSwatch(index)
	return "Interface\\FrontEnd\\Player Colours\\" .. (COLOURS[index] or "Blue") .. ".tga"
end

-- Who plays at each start position: { type = "human" | "ai" | "empty", general = blueprint or nil (random) }
local skirmish = { tab = 1, slots = {}, slotList = { selected = 1, scroll = 0 }, tier = 1,
	generalList = { selected = 0, scroll = 0 }, level = nil, playerFilter = 0 }

local TIERS = { { "CONSCRIPT", "FRONT_END_CHAT_AI_CONSCRIPT" }, { "VETERAN", "FRONT_END_CHAT_AI_VETERAN" }, { "ELITE", "FRONT_END_CHAT_AI_ELITE" } }

-- A new map: the human at the first position, random AI Generals at the others
local function resetSlots(level)
	skirmish.level = level
	skirmish.slots = {}
	-- the count in the name ("2 Player 4 Peaks", "Maps\\8 Player Skye.wkbai"), else a map
	-- folder's start positions (none yet while it compiles: the lobby asks again when it's done)
	local players = tonumber(string.match(string.match(level or "", "([^\\/]+)$") or "", "^(%d+) Player"))
	if not players and level then
		local starts = getLevelStarts(level)
		if #starts > 0 then players = #starts end
	end
	players = players or 2
	for i = 1, players do
		skirmish.slots[i] = { type = (i == 1) and "human" or "ai", colour = ((i - 1) % 8) + 1, team = 0 }
	end
	skirmish.slotList.selected = math.min(2, players)
end

local generalsByBlueprint = nil
local function generals()
	local list = getGenerals()
	if not generalsByBlueprint then
		generalsByBlueprint = {}
		for _, g in ipairs(list) do generalsByBlueprint[g.blueprint] = g end
	end
	return list
end

-- Multiplayer host: the connected guests by lobby id ({ id, name })
local function guestById(id)
	for _, g in ipairs(getLobbyGuests()) do if g.id == id then return g end end
	return nil
end

-- the portraits a human can choose in the lobby (the original's Select Portrait)
local function lobbyPortraits()
	local list = {}
	for _, f in ipairs(listDataFiles("Interface\\FrontEnd\\Portraits")) do
		local lower = string.lower(f)
		if string.sub(lower, -4) == ".tga" and lower ~= "locked general.tga" and lower ~= "random general.tga" then
			list[#list + 1] = "Interface\\FrontEnd\\Portraits\\" .. f
		end
	end
	return list
end

-- wire: for the guests, whose language may be another: the names in English
local function slotText(slot, wire)
	local named = wire and trSource or function(t) return t end
	if slot.type == "human" then
		if slot.name and slot.name ~= "" then return slot.name, 0xFFFFC070 end
		return skirmish.multiplayer and getPlayerName() or named(T("FRONT_END_CHAT_PLAYER_NAME")), 0xFFFFC070
	end
	if slot.type == "ai" and slot.name and slot.name ~= "" then return slot.name, YELLOW end
	if slot.type == "guest" then
		local g = guestById(slot.guest)
		return g and g.name or "-", g and 0xFF80FF80 or GREY
	end
	if slot.type == "empty" then return named(T("FRONT_END_CHAT_AI_PLAYER")), GREY end
	local g = slot.general and generalsByBlueprint and generalsByBlueprint[slot.general]
	local name = named(g and g.name or T("FRONT_END_CHAT_RANDOM_GENERAL"))
	local script = slot.aiScript and slot.aiScript ~= ""
	-- (short enough to stay left of the colour column)
	if script and slot.ministries then name = name .. " [" .. slot.aiScript .. "+Min]"
	elseif script then name = name .. " [" .. slot.aiScript .. "]"
	elseif slot.ministries then name = name .. " [" .. named(tr("fe.ministries", "Ministries")) .. "]" end
	return name, YELLOW
end

-- The AI of an AI position, one choice (wkbai's own): the Kingmaker scripts alone (the default),
-- the ministry AI on top of them (Ministries.h), a Lua AI (LuaAI\<name>.lua: redata's and the
-- mods'), or a Lua AI with the ministries, which it reads and steers (ai.report, ai.giveMission,
-- ai.setWeight). Each is { script, ministries, label }.
local function aiKinds()
	local kinds = { { "", false, tr("fe.kingmaker-default", "Kingmaker (default)") }, { "", true, tr("fe.ministries", "Ministries") } }
	local luaAIs = getLuaAIs()
	for _, name in ipairs(luaAIs) do kinds[#kinds + 1] = { name, false, "Lua " .. name } end
	for _, name in ipairs(luaAIs) do kinds[#kinds + 1] = { name, true, tr("fe.lua-name-ministries", "Lua {name} + Ministries", { name = name }) } end
	return kinds
end

-- The ministries' settings from the positions' choices: "aiMinistries" on when any AI position
-- has them, "aiMinistriesSlots" the bitmask of those positions (bit 0 the first). Old settings
-- (a config's or a test's "aiMinistries", with its "aiMinistriesSlots", 0 for every AI) are first
-- taken into the AI positions' choices.
local function absorbMinistrySettings()
	local s = skirmish.settings
	if (s.aiMinistries or 0) == 0 then return end
	local mask = s.aiMinistriesSlots or 0
	for i, slot in ipairs(skirmish.slots) do
		if slot.type == "ai" and (mask == 0 or (i <= 31 and math.floor(mask / 2 ^ (i - 1)) % 2 == 1)) then slot.ministries = true end
	end
	s.aiMinistries, s.aiMinistriesSlots = 0, 0
end
local function ministrySettingsFromSlots()
	absorbMinistrySettings()
	local mask = 0
	for i, slot in ipairs(skirmish.slots) do
		if slot.type == "ai" and slot.ministries and i <= 31 then mask = mask + 2 ^ (i - 1) end
	end
	-- (sent as these two; absorbed again the next time the players tab shows)
	skirmish.settings.aiMinistries = mask > 0 and 1 or 0
	skirmish.settings.aiMinistriesSlots = mask
end

-- Sent before the start: "H;c1;t0|A:<general>;c2;t0|A;c3;t0|E"
local function slotsRequest()
	local parts = {}
	for i, slot in ipairs(skirmish.slots) do
		if slot.type == "human" then parts[i] = "H"
		elseif slot.type == "guest" then parts[i] = "G" .. slot.guest
		elseif slot.type == "empty" then parts[i] = "E"
		else parts[i] = "A:" .. (slot.general or "") end
		parts[i] = parts[i] .. ";c" .. (slot.colour or 0) .. ";t" .. (slot.team or 0)
		-- Valhalla: the army enlisted (the human's from the Army Enlistment tab, a guest's as it sent it)
		if skirmish.settings.mode == 1 then
			if slot.type == "human" then parts[i] = parts[i] .. (skirmish.armyField or "")
			elseif slot.type == "guest" and slot.army and #slot.army > 0 then parts[i] = parts[i] .. ";v" .. table.concat(slot.army, ",") end
		end
		-- the name it was given (Rename): ";n<name>"
		if (slot.type == "human" or slot.type == "ai") and slot.name and slot.name ~= "" then
			parts[i] = parts[i] .. ";n" .. string.gsub(slot.name, "[|;]", "")
		end
		-- an AI's Lua AI (LuaAI\<name>.lua)
		if slot.type == "ai" and slot.aiScript and slot.aiScript ~= "" then parts[i] = parts[i] .. ";s" .. slot.aiScript end
	end
	request("slots", table.concat(parts, "|"))
end

local function playersTab()
	generals()
	absorbMinistrySettings()
	local slots = skirmish.slots
	-- the start positions
	panel(X(20), Y(88), L(408), L(197))
	drawText(FONT_LIST, X(28), Y(94), "#  " .. T("FRONT_END_CHAT_PLAYER"), WHITE, S)
	drawText(FONT_LIST, X(300), Y(94), T("FRONT_END_CHAT_COLOUR"), WHITE, S)
	drawText(FONT_LIST, X(372), Y(94), T("FRONT_END_CHAT_TEAM"), WHITE, S)
	local rows = {}
	for i, slot in ipairs(slots) do
		local text, colour = slotText(slot)
		-- Valhalla: the points of the army each human enlisted (the original's Points column)
		if skirmish.settings.mode == 1 and (slot.type == "human" or slot.type == "guest") then
			local army = slot.type == "human" and skirmish.army or { alignment = "", list = slot.army or {} }
			text = text .. "  [" .. T("FRONT_END_CHAT_POINTS") .. " " .. (army.alignment == "Random" and "?" or tostring(skirmishArmyCost(army.list))) .. "]"
		end
		rows[i] = { i .. "  " .. text, colour }
	end
	-- tall enough for all 8 positions without scrolling (8 rows of 16, the list's 8 of margin)
	listBox(skirmish.slotList, rows, X(22), Y(110), L(404), L(140), FE_Help.idsFor(nil, "positions"))
	-- colour and team of each position: a click changes them
	for r = 1, 8 do
		local i = skirmish.slotList.scroll + r
		local slot = slots[i]
		if not slot then break end
		local ry = Y(110) + L(4) + (r - 1) * L(16)
		if slot.type ~= "empty" then
			drawImage(colourSwatch(slot.colour), X(304), ry + L(1), L(36), L(14))
			centredText(FONT_LIST, (slot.team or 0) > 0 and tostring(slot.team) or "-", X(372), ry, L(40), L(16), WHITE)
			if hovered(X(300), ry, L(44), L(16)) and mouse.released then slot.colour = (slot.colour % 8) + 1 end
			if hovered(X(368), ry, L(48), L(16)) and mouse.released then slot.team = ((slot.team or 0) + 1) % 5 end
		end
	end
	local sel = slots[skirmish.slotList.selected]
	if button(T("FRONT_END_CHAT_PLAYER_NAME"), X(28), Y(252), L(124), L(24), sel ~= nil and sel.type ~= "human") then
		-- one human: the previous position becomes free
		for _, other in ipairs(slots) do
			if other.type == "human" then other.type = "empty" end
		end
		slots[skirmish.slotList.selected] = { type = "human", colour = sel.colour, team = sel.team }
	end
	if button(T("FRONT_END_CHAT_KICK_GENERAL"), X(160), Y(252), L(124), L(24), sel ~= nil and sel.type == "ai") then
		slots[skirmish.slotList.selected] = { type = "empty", colour = sel.colour, team = sel.team }
	end
	if button(T("FRONT_END_CHAT_ADD_AI_GENERAL"), X(292), Y(252), L(128), L(24), sel ~= nil and sel.type ~= "ai") then
		slots[skirmish.slotList.selected] = { type = "ai", colour = sel.colour, team = sel.team }
	end
	sel = slots[skirmish.slotList.selected]

	-- the AI Generals of the chosen tier; a click puts one at the selected position
	for i, tier in ipairs(TIERS) do
		local x = X(438) + (i - 1) * L(490)
		if button(T(tier[2]), x, Y(90), L(482), L(16), true, skirmish.tier == i) then skirmish.tier = i end
	end
	local list = { { T("FRONT_END_CHAT_RANDOM_GENERAL"), YELLOW } }
	local entries = { false }
	local inTier = {}
	for _, g in ipairs(generals()) do
		if g.category == TIERS[skirmish.tier][1] then inTier[#inTier + 1] = g end
	end
	table.sort(inTier, function(a, b) return a.name < b.name end)
	for _, g in ipairs(inTier) do
		list[#list + 1] = { g.name, YELLOW }
		entries[#entries + 1] = g
	end
	-- the row of the selected position's general
	skirmish.generalList.selected = 0
	if sel and sel.type == "ai" then
		for i, g in ipairs(entries) do
			if (g == false and sel.general == nil) or (g and g.blueprint == sel.general) then skirmish.generalList.selected = i end
		end
	end
	panel(X(437), Y(108), L(1465), L(117))
	local before = skirmish.generalList.selected
	local _, hoveredRow = listBox(skirmish.generalList, list, X(439), Y(110), L(1461), L(113), FE_Help.idsFor(nil, "generals"))
	if skirmish.generalList.selected ~= before and sel then
		local g = entries[skirmish.generalList.selected]
		slots[skirmish.slotList.selected] = { type = "ai", general = g and g.blueprint or nil, colour = sel.colour, team = sel.team, aiScript = sel.aiScript, ministries = sel.ministries }
	end
	-- the selected AI's AI (aiKinds): a click takes the next
	if sel and sel.type == "ai" then
		local kinds = aiKinds()
		local current = 1
		for i, k in ipairs(kinds) do
			if k[1] == (sel.aiScript or "") and k[2] == (sel.ministries == true) then current = i end
		end
		if button(tr("fe.ai-kind", "AI: {kind}", { kind = kinds[current][3] }), X(439), Y(232), L(600), L(24), true, nil, FE_Help.idsFor(nil, "luaai")) then
			local nextKind = kinds[current % #kinds + 1]
			sel.aiScript = nextKind[1] ~= "" and nextKind[1] or nil
			sel.ministries = nextKind[2] or nil
		end
	end

	-- portrait and biography of the general under the mouse, or of the selected position's
	local shown = hoveredRow and entries[hoveredRow]
	if hoveredRow == nil and sel and sel.type == "ai" and sel.general then shown = generalsByBlueprint[sel.general] end
	local bioW = skirmish.multiplayer and L(930) or L(1882)
	panel(X(20), Y(288), bioW, L(712))
	-- the map with each position's start, numbered and in its colour (wkbai's own)
	local mapSize = L(420)
	local mapX, mapY = X(20) + bioW - mapSize - L(10), Y(288) + L(712) - mapSize - L(10)
	if skirmish.level and drawLevelPreview(skirmish.level, mapX, mapY, mapSize, mapSize) then
		local starts = getLevelStarts(skirmish.level)
		-- a map folder named without its count, compiled since it was chosen: a slot per start
		if #starts > 0 and #starts ~= #skirmish.slots and not string.match(string.match(skirmish.level, "([^\\/]+)$") or "", "^%d+ Player") then
			resetSlots(skirmish.level)
			slots = skirmish.slots
		end
		for i, start in ipairs(starts) do
			local slot = slots[i]
			local sx, sy = mapX + start.x * mapSize, mapY + start.y * mapSize
			-- the slot's flag (the in-game diplomacy window's Player Flag <colour>), faded for a
			-- position nobody plays; its number above it, white on a soft shadow
			local fw, fh = L(48), L(24)
			local playing = slot and slot.type ~= "empty"
			local flag = "Interface\\InGame\\Diplomacy\\Player Flag " .. ((playing and (slot.colour or 0)) or 0) .. ".tga"
			drawImage(flag, sx - fw / 2, sy - fh / 2, fw, fh, playing and 0xFFFFFFFF or 0x80FFFFFF)
			local ny = sy - fh / 2 - L(24)
			for _, d in ipairs({ { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } }) do
				centredText(FONT_BUTTON, tostring(i), sx - fw / 2 + L(d[1] * 2), ny + L(d[2] * 2), fw, L(24), 0x90000000)
			end
			centredText(FONT_BUTTON, tostring(i), sx - fw / 2, ny, fw, L(24), playing and WHITE or 0xC0FFFFFF)
		end
	end
	if skirmish.multiplayer then
		-- the guests: a click puts one at the selected position
		panel(X(960), Y(288), L(942), L(200))
		drawText(FONT_LIST, X(968), Y(294), T("FRONT_END_CHAT_PLAYER") .. " (" .. tr("fe.name-host", "{name}, host", { name = getPlayerName() }) .. ")", WHITE, S)
		local guests = getLobbyGuests()
		local rows = {}
		for i, g in ipairs(guests) do
			local at = nil
			for si, slot in ipairs(slots) do if slot.type == "guest" and slot.guest == g.id then at = si end end
			local state = at and ("  " .. (skirmish.ready[g.id] and tr("fe.ready", "ready") or tr("fe.not-ready", "not ready"))) or ""
			rows[i] = { g.name .. (at and ("  (" .. at .. ")") or "") .. state, at and 0xFF80FF80 or YELLOW }
		end
		skirmish.guestList = skirmish.guestList or { selected = 0, scroll = 0 }
		skirmish.guestList.selected = 0
		-- "Remove" at the end of the row under the mouse disconnects that guest
		local listX, listY, listW = X(962), Y(312), L(938)
		local removeX = listX + listW - L(100)
		local removing = nil
		for r = 1, #guests - skirmish.guestList.scroll do
			local ry = listY + L(4) + (r - 1) * L(16)
			if ry + L(16) > listY + L(174) then break end
			if hovered(listX, ry, listW, L(16)) then
				local hot = hovered(removeX, ry, L(100), L(16))
				drawText(FONT_LIST, removeX + L(10), ry, tr("fe.remove", "Remove"), hot and 0xFF6060FF or GREY, S)
				if hot and mouse.pressed then removing = guests[skirmish.guestList.scroll + r] end
			end
		end
		local _, row = listBox(skirmish.guestList, rows, listX, listY, listW, L(174), FE_Help.idsFor(nil, "guests"))
		if removing then
			request("kick_guest", tostring(removing.id))
			skirmish.guestList.selected = 0
		end
		if skirmish.guestList.selected > 0 and sel then
			local g = guests[skirmish.guestList.selected]
			for _, other in ipairs(slots) do
				if other.type == "guest" and other.guest == g.id then other.type = "empty"; other.guest = nil end
			end
			slots[skirmish.slotList.selected] = { type = "guest", guest = g.id, colour = sel.colour, team = sel.team }
		end
		if #guests == 0 then
			drawText(FONT_LIST, X(970), Y(316), tr("fe.waiting-for-players-to-join", "Waiting for players to join ..."), GREY, S)
		end
		chatPanel(X(960), Y(496), L(942), L(504))
	end
	if shown then
		if shown.portrait ~= "" then drawImage(shown.portrait, X(30), Y(298), L(150), L(200)) end
		drawText(FONT_LIST, X(192), Y(300), shown.name, YELLOW, S)
		local y = Y(320)
		for _, line in ipairs(wrapText(FONT_LIST, shown.biography or "", bioW - L(192) - L(440))) do
			drawText(FONT_LIST, X(192), y, line, 0xFFE6E6E6, S)
			y = y + L(16)
		end
	elseif hoveredRow == 1 then
		drawText(FONT_LIST, X(192), Y(300), T("FRONT_END_CHAT_RANDOM_GENERAL"), YELLOW, S)
	end
	-- the original's Rename (a human's or an AI General's position) and Select Portrait (the
	-- human's own, shown here)
	if sel and (sel.type == "human" or sel.type == "ai") and not skirmish.renaming then
		if button(T("FRONT_END_CHAT_RENAME"), X(30), Y(966), L(150), L(24)) then
			skirmish.renaming = skirmish.slotList.selected
			skirmish.renameField = { text = sel.name or "" }
			focusedField = skirmish.renameField
		end
	end
	if sel and sel.type == "human" then
		local portraits = lobbyPortraits()
		if button(T("FRONT_END_CHAT_PORTRAIT"), X(190), Y(966), L(150), L(24), #portraits > 0 and not skirmish.renaming) then
			local current = 0
			for i, p in ipairs(portraits) do if p == skirmish.humanPortrait then current = i end end
			skirmish.humanPortrait = portraits[current % #portraits + 1]
		end
		if not shown and skirmish.humanPortrait then
			drawImage(skirmish.humanPortrait, X(30), Y(298), L(150), L(200))
			drawText(FONT_LIST, X(192), Y(300), (slotText(sel)), 0xFFFFC070, S)
		end
	end
end


-- The game settings (QuickSkirmishMenu::setSetting), with the original's defaults (but Clear Fog Of War off)
local SETTINGS = {
	mode = 0, startFood = 500, startWood = 500, startGold = 200, populationLimit = 200,
	randomiseResources = 2, kingPiece = 0, clearFogOfWar = 0, allowDiplomacy = 0, teamReconnaissance = 0,
	barbarianTribes = 0, teamPlacement = 0, resourcePoints = 2500, victoryPointLimit = 10000, valhallaModeFood = 20000,
	unitLives = 0, capturableFlags = 4, aggressiveAI = 1, aiFreePeasants = 1, recordGame = 0,
	aiTakeOver = 1, allowSpectators = 0, maxSpectators = 4, modPolicy = 0, buildPolicy = 1, allowAgents = 1,
	-- spectators as the host's guests (0) or through the spectator relay (1, Options > Online),
	-- which shows them the game so many seconds late
	spectatorMode = 0, spectatorDelay = 120, relaySnapshotEvery = 5,
	pauseMinutes = 5, pauseWindowMinutes = 30, -- each player's pause time in every window of game time
	-- wkbai's ministry AI (Ministries.h): an AI General a government of departments; chosen per
	-- AI position on the players tab (aiKinds), sent as these two (ministrySettingsFromSlots)
	aiMinistries = 0, aiMinistriesSlots = 0,
	-- wkbai's own (Environment.h): day and night, seasons and weather, all off
	dayNight = 0, dayLength = 20, startHour = 8, seasons = 0, seasonLength = 30, startSeason = 0, tempScale = 0,
	weatherSpring = 3, weatherSummer = 3, weatherAutumn = 3, weatherWinter = 3, -- random: chosen every year
	cloudWeather = 0, cloudCover = 45, -- the sky without the seasons (cloud cover in percent)
	-- the map's climate (Climate.h, with the seasons): -1 the map's (map.json's, an original
	-- map's from its latitude and tiles, else classic), 10 from the latitude and the map, 0
	-- classic, 1-9 a class; the latitude -99 the map's, else degrees (north +)
	climate = -1, latitude = -99,
	moonPhase = 0, -- 0 Natural (the moon of the starting season's first day in AD 1000, on over the game's days), 1-8 a fixed phase (MOON_PHASES)
	-- how often the weather changes: 0 Frequent, 1 Normal, 2 Seldom, 3 Random, 4 Custom (the
	-- minutes between changes, the weathers allowed: bit n of weatherTypes, CLOUD_WEATHERS[n + 2])
	weatherStability = 3, weatherMinChange = 3, weatherMaxChange = 10, weatherTypes = 1023,
	-- the peasants' lodging (PeasantLodging.h): they sleep in their houses, villages, manors and
	-- castles at night (with day and night); the farmers spend the winter indoors (with the seasons)
	peasantsSleep = 1, farmersWinter = 1,
	-- river currents (ServerEnvironment.h, with the seasons): the water's flow carries and hurts
	-- the units in it, they swim to the shore; a game setting, the same for every player
	riverCurrents = 1,
	-- the kinds of fog (FogKinds.h, with the seasons): the fog weather from mist to dense, morning
	-- fog, sea fog, cloud on the hills; a game setting, the same for every player; off at first
	fogKinds = 0,
	-- artillery breaks the ice (ServerEnvironment.h, with the seasons): shots on frozen water open
	-- holes, who stands there falls in, the holes freeze over again in the frost
	breakingIce = 1,
	-- the wind (Wind.h): on, blowing by the weather from a random (mostly westerly) way, veering;
	-- windFrom 0 random, 1-8 N .. NW; windStrength 0 by the weather, 1-5 calm .. gale; its
	-- effects on the game (wildfires, wind chill)
	wind = 1, windFrom = 0, windStrength = 0, windVeers = 1, windEffects = 1,
	-- ebb and tide (Tide.h): the open sea falls and rises twice a day by the moon; flats, units
	-- cut off, boats aground; a game setting, the same for every player
	tides = 1,
	cheatMode = 0, -- the F9 panel (time of day, season, weather); skirmish against the AI only
}
skirmish.settings = {}
for k, v in pairs(SETTINGS) do skirmish.settings[k] = v end

local function settingsRequests()
	for name, value in pairs(skirmish.settings) do
		request("skirmish_setting", name .. "=" .. math.floor(value))
	end
end

-- A round button of the original (Check_Box_*): on, off or greyed out; returns true when clicked.
-- help: its help ids (else the options row's); label: the text beside it, which gets the same help
local function roundButton(x, y, size, on, enabled, help, label)
	local hot = enabled and hovered(x, y, size, size)
	help = help or FE_Help.context
	if help and label then helpZone(help, x, y, size + L(12) + textWidth(FONT_LIST, label, S), size) end
	uiElement(on and "switch:on" or "switch:off", label or "", x, y, size, size, enabled, help)
	local art = "Interface\\FrontEnd\\Check_Box_" .. (not enabled and "Grey" or (on and "On" or (hot and "Blank_High" or "Blank"))) .. ".tga"
	drawImage(art, x, y, size, size)
	return hot and mouse.released
end

-- "Start paused", in the skirmish lobby, on the campaign map, the Tutorial and the Load Game
-- screen: one switch for every single-player game, a save game and a replay too. The game waits,
-- once loaded, until the player unpauses it (global: this file is at Lua's 200 locals)
function FE_StartPausedSwitch(x, y, size)
	local on, label = getStartPaused(), tr("fe.start-paused", "Start paused")
	if roundButton(x, y, size, on, true, FE_Help.idsFor(nil, "startPaused"), label) then setStartPaused(not on) end
	drawText(FONT_LIST, x + size + L(12), y + (size - fontHeight(FONT_LIST, S)) / 2, label, WHITE, S)
end

-- A - or + button that steps on the press and again while held: after 0.4 s, then faster and
-- faster (from 6 to 30 steps a second over 2 s). Returns how many steps to take this frame.
local stepperHold = {} -- the button held: its key, when the press began, when it steps next
local function stepperButton(kind, key, x, y, size, help)
	local hot = hovered(x, y, size, size)
	-- (the setting's help: "startFood" for "startFood-")
	uiElement("stepper:" .. key, kind, x, y, size, size, true, help or FE_Help.idsFor(nil, (string.gsub(key, "[%+%-]$", ""))))
	local suffix = (hot and mouse.down) and "_Dep" or (hot and "_High" or "")
	drawImage("Interface\\FrontEnd\\" .. kind .. "_Button" .. suffix .. ".tga", x, y, size, size)
	local t = getTime()
	if hot and mouse.pressed then
		stepperHold = { key = key, start = t, nextStep = t + 0.4 }
		return 1
	end
	if stepperHold.key ~= key then return 0 end
	if not (hot and mouse.down) then
		stepperHold = {}
		return 0
	end
	local steps = 0
	while t >= stepperHold.nextStep and steps < 10 do
		steps = steps + 1
		local held = t - stepperHold.start - 0.4
		stepperHold.nextStep = stepperHold.nextStep + 1 / (6 + 24 * math.min(1, held / 2))
	end
	return steps
end

-- A value with - and + buttons, as the original's Start Food etc. Shift makes each step ten
-- times as large (population: 100 instead of 10).
-- zeroText: shown for 0 (the Unit Lives' "Infinite")
local function stepperRow(label, icon, name, step, min, max, y, zeroText)
	local s = skirmish.settings
	local lw = textWidth(FONT_LIST, label, S)
	drawText(FONT_LIST, X(170) - lw, y + L(18), label, WHITE, S)
	if icon then drawImage(icon, X(174), y + L(12), L(20), L(24)) end
	local big = (isShiftHeld and isShiftHeld()) and step * 10 or step
	local down = stepperButton("Minus", name .. "-", X(200), y, L(52))
	if down > 0 then s[name] = math.max(min, s[name] - big * down) end
	local shown = (zeroText and math.floor(s[name]) == 0) and zeroText or tostring(math.floor(s[name]))
	centredText(FONT_LIST, shown, X(260), y, L(620), L(52), WHITE)
	local up = stepperButton("Plus", name .. "+", X(892), y, L(52))
	if up > 0 then s[name] = math.min(max, s[name] + big * up) end
end

local RESOURCE_LEVELS = { "FRONT_END_SETTINGS_RESOURCE_LEVEL_OFF", "FRONT_END_SETTINGS_RESOURCE_LEVEL_LOW",
	"FRONT_END_SETTINGS_RESOURCE_LEVEL_MEDIUM", "FRONT_END_SETTINGS_RESOURCE_LEVEL_HIGH" }

local function settingsTab()
	local s = skirmish.settings
	-- the map: a filter by player count, the list (map preview still to come)
	panel(X(106), Y(123), L(742), L(364))
	-- the map's image, square and centred (the original letterboxes it the same way)
	if skirmish.level and not drawLevelPreview(skirmish.level, X(106) + (L(742) - L(364)) / 2, Y(123), L(364), L(364)) then
		local name = FE_Help.mapName(levelDisplayName(skirmish.level))
		centredText(FONT_BUTTON, name, X(106), Y(123), L(742), L(364), WHITE)
	end
	if button(T("FRONT_END_SETTINGS_MAP_ALL"), X(965), Y(127), L(680), L(30), true, skirmish.playerFilter == 0) then
		skirmish.playerFilter = 0
	end
	for n = 2, 8 do
		local x = X(1655) + (n - 2) * L(35)
		local hot = hovered(x, Y(126), L(32), L(32))
		drawImage("Interface\\FrontEnd\\Check_Box_" .. ((skirmish.playerFilter == n) and "On" or (hot and "Blank_High" or "Blank")) .. ".tga", x, Y(126), L(32), L(32))
		centredText(FONT_LIST, tostring(n), x, Y(126), L(32), L(32), WHITE)
		if hot and mouse.released then skirmish.playerFilter = n end
	end
	-- a new filter keeps the chosen map selected where it is still listed
	if skirmish.playerFilter ~= skirmish.listedFilter then
		skirmish.listedFilter = skirmish.playerFilter
		local levels = levelList(skirmish.playerFilter)
		levelState.selected, levelState.scroll = 1, 0
		for i, l in ipairs(levels) do
			if l == skirmish.level then levelState.selected = i end
		end
	end
	local chosen = levelPicker(X(955), Y(167), L(945), L(323), skirmish.playerFilter)
	if chosen and chosen ~= skirmish.level then
		resetSlots(chosen)
		request("select_level", chosen)
	end

	-- the resources (Standard mode) or the Valhalla settings
	if s.mode == 0 then
		stepperRow(T("FRONT_END_SETTINGS_START_FOOD"), "Interface\\InGame\\Info Panel\\Chicken.tga", "startFood", 100, 0, 100000, Y(514))
		stepperRow(T("FRONT_END_SETTINGS_START_WOOD"), "Interface\\InGame\\Info Panel\\Tree.tga", "startWood", 100, 0, 100000, Y(590))
		stepperRow(T("FRONT_END_SETTINGS_START_GOLD"), "Interface\\InGame\\Info Panel\\Coin.tga", "startGold", 50, 0, 100000, Y(666))
		stepperRow(T("FRONT_END_SETTINGS_POPULATION_LIMIT"), "Interface\\InGame\\Info Panel\\Man.tga", "populationLimit", 10, 10, 10000, Y(742))
		local lw = textWidth(FONT_LIST, T("FRONT_END_SETTINGS_RESOURCE_LEVEL"), S)
		drawText(FONT_LIST, X(170) - lw, Y(838), T("FRONT_END_SETTINGS_RESOURCE_LEVEL"), WHITE, S)
		if button(T(RESOURCE_LEVELS[s.randomiseResources + 1]), X(200), Y(826), L(744), L(38), nil, nil, FE_Help.idsFor(nil, "randomiseResources")) then
			s.randomiseResources = (s.randomiseResources + 1) % 4
		end
	else
		stepperRow(T("FRONT_END_SETTINGS_RESOURCE_POINTS"), nil, "resourcePoints", 250, 0, 100000, Y(514))
		stepperRow(T("FRONT_END_SETTINGS_VICTORY_TIME"), nil, "victoryPointLimit", 1000, 1000, 1000000, Y(590))
		stepperRow(T("FRONT_END_SETTINGS_VALHALLA_MODE_FOOD"), nil, "valhallaModeFood", 1000, 0, 1000000, Y(666))
		stepperRow(T("FRONT_END_SETTINGS_UNIT_LIVES"), nil, "unitLives", 1, 0, 100, Y(742), T("FRONT_END_SETTINGS_UNIT_LIVES_INFINITE"))
		stepperRow(T("FRONT_END_SETTINGS_CAPTURABLE_FLAGS"), nil, "capturableFlags", 1, 0, 20, Y(818))
	end

	-- the mode, and the switches
	if roundButton(X(958), Y(514), L(52), s.mode == 0, true, FE_Help.idsFor(nil, "mode"), T("FRONT_END_SETTINGS_GAME_TYPE_STANDARD_MODE")) then s.mode = 0 end
	drawText(FONT_LIST, X(1022), Y(532), T("FRONT_END_SETTINGS_GAME_TYPE_STANDARD_MODE"), s.mode == 0 and YELLOW or WHITE, S)
	if roundButton(X(958), Y(590), L(52), s.mode == 1, true, FE_Help.idsFor(nil, "mode"), T("FRONT_END_SETTINGS_GAME_TYPE_VALHALLA_MODE")) then s.mode = 1 end
	drawText(FONT_LIST, X(1022), Y(608), T("FRONT_END_SETTINGS_GAME_TYPE_VALHALLA_MODE"), s.mode == 1 and YELLOW or WHITE, S)
	-- Team Placement (WKB.exe's Settings - CheckBox - Team Placement): a team's members start side by side
	if roundButton(X(958), Y(666), L(52), (s.teamPlacement or 0) ~= 0, true, FE_Help.idsFor(nil, "teamPlacement"), T("FRONT_END_SETTINGS_TEAM_PLACEMENT")) then s.teamPlacement = ((s.teamPlacement or 0) ~= 0) and 0 or 1 end
	drawText(FONT_LIST, X(1022), Y(684), T("FRONT_END_SETTINGS_TEAM_PLACEMENT"), WHITE, S)
	-- multiplayer: Lock Server (WKB.exe's Chat - CheckBox - Lock Server): no more guests join
	if skirmish.multiplayer then
		if roundButton(X(958), Y(742), L(52), skirmish.lockServer == true, true, FE_Help.idsFor(nil, "lockServer"), T("FRONT_END_CHAT_LOCK_SERVER")) then
			skirmish.lockServer = not skirmish.lockServer
			request("skirmish_setting", "lockServer=" .. (skirmish.lockServer and 1 or 0))
		end
		drawText(FONT_LIST, X(1022), Y(760), T("FRONT_END_CHAT_LOCK_SERVER"), WHITE, S)
	else
		FE_StartPausedSwitch(X(958), Y(742), L(52))
	end
	local switches = {
		{ "clearFogOfWar", "FRONT_END_SETTINGS_FOG_OF_WAR", Y(590) },
		{ "allowDiplomacy", "FRONT_END_SETTINGS_ALLOW_DIPLOMACY", Y(666) },
		{ "teamReconnaissance", "FRONT_END_SETTINGS_TEAM_RECONNAISSANCE", Y(742) },
		{ "barbarianTribes", "FRONT_END_SETTINGS_BARBARIAN_TRIBES", Y(818) },
	}
	if s.mode == 0 then
		table.insert(switches, 1, { "kingPiece", "FRONT_END_SETTINGS_GAME_TYPE_KING_PIECE", Y(514) })
	end
	for _, sw in ipairs(switches) do
		local name, key, y = sw[1], sw[2], sw[3]
		if roundButton(X(1393), y, L(52), s[name] ~= 0, true, FE_Help.idsFor(nil, name), T(key)) then s[name] = (s[name] ~= 0) and 0 or 1 end
		drawText(FONT_LIST, X(1457), y + L(18), T(key), WHITE, S)
	end
	-- wkbre2's own: the AI with fewer peasants that attacks whenever it can afford an army
	if roundButton(X(1393), Y(894), L(52), s.aggressiveAI ~= 0, true, FE_Help.idsFor(nil, "aggressiveAI"), tr("fe.aggressive-ai", "Aggressive AI")) then s.aggressiveAI = (s.aggressiveAI ~= 0) and 0 or 1 end
	drawText(FONT_LIST, X(1457), Y(912), tr("fe.aggressive-ai", "Aggressive AI"), WHITE, S)
	-- wkbai's own: a peasant's food for every AI every 30 s of the first 20 minutes (with Aggressive AI)
	if s.mode == 0 then
		local label, enabled = tr("fe.free-peasants", "Free peasants for the AI"), s.aggressiveAI ~= 0
		if roundButton(X(958), Y(818), L(52), s.aiFreePeasants ~= 0, enabled, FE_Help.idsFor(nil, "aiFreePeasants"), label) then s.aiFreePeasants = (s.aiFreePeasants ~= 0) and 0 or 1 end
		drawText(FONT_LIST, X(1022), Y(836), label, enabled and WHITE or GREY, S)
	end
	-- wkbre2's own: the game recorded, to watch again (Load Game, Replays) without fog of war
	if roundButton(X(1393), Y(970), L(52), s.recordGame ~= 0, true, FE_Help.idsFor(nil, "recordGame"), tr("fe.record-game", "Record game")) then s.recordGame = (s.recordGame ~= 0) and 0 or 1 end
	drawText(FONT_LIST, X(1457), Y(988), tr("fe.record-game", "Record game"), WHITE, S)
	-- wkbre2's own, multiplayer: an AI General plays on for a guest who leaves; guests with no
	-- position (and ones who join the running game) may watch, up to a number
	if skirmish.multiplayer then
		if roundButton(X(200), Y(894), L(52), s.aiTakeOver ~= 0, true, FE_Help.idsFor(nil, "aiTakeOver"), tr("fe.ai-takes-over-players-who-leave", "AI takes over players who leave")) then s.aiTakeOver = (s.aiTakeOver ~= 0) and 0 or 1 end
		drawText(FONT_LIST, X(264), Y(912), tr("fe.ai-takes-over-players-who-leave", "AI takes over players who leave"), WHITE, S)
		if roundButton(X(200), Y(970), L(52), s.allowSpectators ~= 0, true, FE_Help.idsFor(nil, "allowSpectators"), tr("fe.allow-spectators", "Allow spectators")) then s.allowSpectators = (s.allowSpectators ~= 0) and 0 or 1 end
		drawText(FONT_LIST, X(264), Y(988), tr("fe.allow-spectators", "Allow spectators"), WHITE, S)
		-- which mods guests may have: the host's game logic always (mods that change only looks
		-- are free); the host sends its logic mods; no mods at all; only the host's own mods
		local MOD_POLICIES = FE_Texts{ trk("lobby.mods-same-game-logic-as-the-host", "Mods: same game logic as the host"), trk("lobby.mods-the-host-sends-its-own", "Mods: the host sends its own"), trk("lobby.mods-none-allowed", "Mods: none allowed"), trk("lobby.mods-only-the-hosts", "Mods: only the host's") }
		if button(MOD_POLICIES[s.modPolicy + 1], X(520), Y(900), L(424), L(34)) then
			s.modPolicy = (s.modPolicy + 1) % 4
			request("skirmish_setting", "modPolicy=" .. s.modPolicy)
		end
		-- which wkbai guests must run (BuildIdentity): the same network version at least; the same
		-- version (commit, unmodified) by default; an identical build, its code proved by a challenge
		local BUILD_POLICIES = FE_Texts{ trk("lobby.builds-any-of-this-network-version", "Builds: any of this network version"), trk("lobby.builds-the-hosts-version", "Builds: the host's version"), trk("lobby.builds-identical-to-the-hosts", "Builds: identical to the host's") }
		if button(BUILD_POLICIES[s.buildPolicy + 1], X(960), Y(900), L(420), L(34)) then
			s.buildPolicy = (s.buildPolicy + 1) % 3
			request("skirmish_setting", "buildPolicy=" .. s.buildPolicy)
		end
		-- each player's pause: so many minutes in every so many of game time (the speed is fixed)
		local PAUSES, WINDOWS = { 0, 1, 2, 3, 5, 10, 15, 30 }, { 10, 15, 20, 30, 45, 60, 90, 120 }
		local function nextOf(list, v) for i, x in ipairs(list) do if x > v then return x end end return list[1] end
		if button(s.pauseMinutes == 0 and tr("fe.pause-off", "Pause: off") or tr("fe.pause-minutes-min-each", "Pause: {minutes} min each", { minutes = s.pauseMinutes }), X(520), Y(944), L(208), L(34), true, false, FE_Help.idsFor(nil, "pauseMinutes")) then
			s.pauseMinutes = nextOf(PAUSES, s.pauseMinutes)
			request("skirmish_setting", "pauseMinutes=" .. s.pauseMinutes)
		end
		if button(tr("fe.in-every-minutes-min", "in every {minutes} min", { minutes = s.pauseWindowMinutes }), X(736), Y(944), L(208), L(34), s.pauseMinutes ~= 0, false, FE_Help.idsFor(nil, "pauseWindowMinutes")) then
			s.pauseWindowMinutes = nextOf(WINDOWS, s.pauseWindowMinutes)
			request("skirmish_setting", "pauseWindowMinutes=" .. s.pauseWindowMinutes)
		end
		-- agent control: guests whose game a program plays (Options > Agent control) may join or not
		if button(s.allowAgents ~= 0 and tr("fe.agent-players-allowed", "Agent players: allowed") or tr("fe.agent-players-not-allowed", "Agent players: not allowed"), X(960), Y(944), L(420), L(34)) then
			s.allowAgents = (s.allowAgents ~= 0) and 0 or 1
			request("skirmish_setting", "allowAgents=" .. s.allowAgents)
		end
		if s.allowSpectators ~= 0 then
			-- how many: up to 12 as the host's guests, up to 200 through the relay
			local most = s.spectatorMode ~= 0 and 200 or 12
			s.maxSpectators = math.min(most, s.maxSpectators)
			drawText(FONT_LIST, X(520), Y(988), tr("fe.at-most", "at most"), WHITE, S)
			local down = stepperButton("Minus", "maxSpectators-", X(610), Y(970), L(52))
			if down > 0 then s.maxSpectators = math.max(1, s.maxSpectators - down * (s.maxSpectators > 20 and 10 or 1)) end
			centredText(FONT_LIST, tostring(math.floor(s.maxSpectators)), X(666), Y(970), L(80), L(52), WHITE)
			local up = stepperButton("Plus", "maxSpectators+", X(750), Y(970), L(52))
			if up > 0 then s.maxSpectators = math.min(most, s.maxSpectators + up * (s.maxSpectators >= 20 and 10 or 1)) end
			-- where they watch: as the host's guests, or through the spectator relay (the host's
			-- Options > Online), so many seconds late
			local relaySet = getOptionText("spectatorRelay") ~= ""
			if button(s.spectatorMode ~= 0 and tr("fe.spectators-through-the-relay", "Spectators: through the relay") or tr("fe.spectators-as-guests", "Spectators: as guests"), X(820), Y(980), L(300), L(34), true, false, FE_Help.idsFor(nil, "spectatorMode")) then
				s.spectatorMode = (s.spectatorMode ~= 0) and 0 or 1
				request("skirmish_setting", "spectatorMode=" .. s.spectatorMode)
			end
			if s.spectatorMode ~= 0 then
				local DELAYS = { 0, 30, 60, 120, 180, 300, 600 }
				local function nextDelay(v) for _, x in ipairs(DELAYS) do if x > v then return x end end return DELAYS[1] end
				if button(tr("fe.delay-seconds-s", "Delay: {seconds} s", { seconds = s.spectatorDelay }), X(1130), Y(980), L(240), L(34), true, false, FE_Help.idsFor(nil, "spectatorDelay")) then
					s.spectatorDelay = nextDelay(s.spectatorDelay)
					request("skirmish_setting", "spectatorDelay=" .. s.spectatorDelay)
				end
				if not relaySet then
					drawText(FONT_LIST, X(820), Y(1020), tr("fe.no-spectator-relay-set-options-online", "No spectator relay set (Options > Online)"), 0xFF5050FF, S)
				elseif s.spectatorDelay == 0 then
					drawText(FONT_LIST, X(820), Y(1020), tr("fe.no-delay-a-spectator-sees-the-game-live", "No delay: a spectator sees the game live"), 0xFF5050FF, S)
				end
			end
		end
	end
end

-- wkbai's own: day and night, seasons and weather (Environment.h), each off by default
local SEASON_NAMES = FE_Texts{ trk("season.spring", "Spring"), trk("season.summer", "Summer"), trk("season.autumn", "Autumn"), trk("season.winter", "Winter") }
local TEMPERATURE_SCALES = FE_Texts{ trk("temperature.celsius", "Celsius"), trk("temperature.fahrenheit", "Fahrenheit"), trk("temperature.kelvin", "Kelvin") }
local SEVERITIES = FE_Texts{ trk("severity.gentle", "Gentle"), trk("severity.normal", "Normal"), trk("severity.harsh", "Harsh"), trk("severity.random", "Random") }
local CLOUD_WEATHERS = FE_Texts{ trk("weather.by-the-cloud-cover", "By the cloud cover"), trk("weather.clear", "Clear"), trk("weather.cloudy", "Cloudy"), trk("weather.rain", "Rain"), trk("weather.heavy-rain", "Heavy rain"), trk("weather.thunderstorm", "Thunderstorm"), trk("weather.fog", "Fog"),
	trk("weather.snow", "Snow"), trk("weather.blizzard", "Blizzard"), trk("weather.heatwave", "Heatwave"), trk("weather.drought", "Drought") }
local STABILITIES = FE_Texts{ trk("stability.frequent", "Frequent"), trk("stability.normal", "Normal"), trk("stability.seldom", "Seldom"), trk("stability.random", "Random"), trk("stability.custom", "Custom") }
local MOON_PHASES = FE_Texts{ trk("moon.natural-ad-1000s-on-by-the-days", "Natural (AD 1000's, on by the days)"), trk("moon.new-moon", "New moon"), trk("moon.waxing-crescent", "Waxing crescent"), trk("moon.first-quarter", "First quarter"),
	trk("moon.waxing-gibbous", "Waxing gibbous"), trk("moon.full-moon", "Full moon"), trk("moon.waning-gibbous", "Waning gibbous"), trk("moon.third-quarter", "Third quarter"), trk("moon.waning-crescent", "Waning crescent") }
local STABILITY_NOTES = FE_Texts{ trk("stability.note.a-new-weather-every-1-to-4-minutes", "A new weather every 1 to 4 minutes."), trk("stability.note.a-new-weather-every-3-to-10-minutes", "A new weather every 3 to 10 minutes."),
	trk("stability.note.a-new-weather-every-8-to-20-minutes", "A new weather every 8 to 20 minutes."), trk("stability.note.each-weather-lasts-10-35-of-a-seasons", "Each weather lasts 10-35% of a season's length (45 s - 10 min).") }
-- the weathers each season can bring (ServerEnvironment.cpp WEATHER_WEIGHTS), by EnvWeather + 1
local SEASON_WEATHERS = {
	{ true, true, true, true, true, true, true, false, false, false },   -- spring
	{ true, true, true, true, true, true, false, false, true, true },    -- summer
	{ true, true, true, true, true, true, true, false, false, false },   -- autumn
	{ true, true, true, false, false, true, true, true, false, false },  -- winter
}
local function weatherAllowed(s, w) return math.floor(s.weatherTypes / 2 ^ (w - 1)) % 2 == 1 end
local function weatherTab()
	local s = skirmish.settings
	local function switch(name, label, x, y)
		if roundButton(x, y, L(52), s[name] ~= 0, true, FE_Help.idsFor(nil, name), label) then s[name] = (s[name] ~= 0) and 0 or 1 end
		drawText(FONT_LIST, x + L(64), y + L(18), label, s[name] ~= 0 and YELLOW or WHITE, S)
	end
	local function note(x, y, text, width)
		for i, line in ipairs(wrapText(FONT_LIST, text, width or L(870))) do drawText(FONT_LIST, x, y + (i - 1) * L(22), line, GREY, S) end
	end
	panel(X(28), Y(100), L(930), L(940))
	panel(X(968), Y(100), L(930), L(940))
	-- the day: its length, the hour the game starts at
	switch("dayNight", tr("fe.day-and-night", "Day and night"), X(60), Y(124))
	note(X(60), Y(186), tr("note.the-sun-moves-over-the-day-its-shadows", "The sun moves over the day; its shadows follow it. At night sight ranges and the fog of war are shorter, except near lit buildings and fires."))
	if s.dayNight ~= 0 then
		stepperRow(tr("fe.day-min", "Day (min)"), nil, "dayLength", 1, 2, 240, Y(266))
		stepperRow(tr("fe.start-hour", "Start hour"), nil, "startHour", 1, 0, 23, Y(342))
		-- the moon's phase: its lit part, its light and its shadows at night
		local lw = textWidth(FONT_LIST, tr("fe.moon", "Moon"), S)
		drawText(FONT_LIST, X(170) - lw, Y(404), tr("fe.moon", "Moon"), WHITE, S)
		if button(MOON_PHASES[s.moonPhase + 1], X(200), Y(394), L(744), L(36), nil, nil, FE_Help.idsFor(nil, "moonPhase")) then
			s.moonPhase = (s.moonPhase + 1) % #MOON_PHASES
		end
	end
	-- the seasons: their length (never shorter than a day), the first, the temperature's scale
	switch("seasons", tr("fe.seasons-and-weather", "Seasons and weather"), X(60), Y(444))
	note(X(60), Y(506), tr("note.temperature-and-weather-by-season-rain", "Temperature and weather by season: rain, storms, fog, snow, heatwaves and droughts, with their effects on the game."))
	if s.seasons ~= 0 then
		local shortest = (s.dayNight ~= 0) and s.dayLength or 2
		if s.seasonLength < shortest then s.seasonLength = shortest end
		stepperRow(tr("fe.season-min", "Season (min)"), nil, "seasonLength", 1, shortest, 600, Y(566))
		local lw = textWidth(FONT_LIST, tr("fe.first-season", "First season"), S)
		drawText(FONT_LIST, X(170) - lw, Y(658), tr("fe.first-season", "First season"), WHITE, S)
		if button(SEASON_NAMES[s.startSeason + 1], X(200), Y(646), L(744), L(38), nil, nil, FE_Help.idsFor(nil, "startSeason")) then s.startSeason = (s.startSeason + 1) % 4 end
		lw = textWidth(FONT_LIST, tr("fe.temperature", "Temperature"), S)
		drawText(FONT_LIST, X(170) - lw, Y(724), tr("fe.temperature", "Temperature"), WHITE, S)
		if button(TEMPERATURE_SCALES[s.tempScale + 1], X(200), Y(712), L(744), L(38), nil, nil, FE_Help.idsFor(nil, "tempScale")) then s.tempScale = (s.tempScale + 1) % 3 end
		if s.dayNight ~= 0 then
			note(X(60), Y(780), tr("fe.a-season-lasts-at-least-one-day-minutes-min", "A season lasts at least one day ({minutes} min).", { minutes = math.floor(s.dayLength) }))
		end
		-- how often the weather changes
		lw = textWidth(FONT_LIST, tr("fe.weather-changes", "Weather changes"), S)
		drawText(FONT_LIST, X(170) - lw, Y(832), tr("fe.weather-changes", "Weather changes"), WHITE, S)
		if button(STABILITIES[s.weatherStability + 1], X(200), Y(820), L(744), L(38)) then
			s.weatherStability = (s.weatherStability + 1) % #STABILITIES
		end
		if s.weatherStability == 4 then
			-- the minutes between changes: the shortest never above the longest
			stepperRow(tr("fe.min-min", "Min. (min)"), nil, "weatherMinChange", 1, 1, 120, Y(880))
			if s.weatherMaxChange < s.weatherMinChange then s.weatherMaxChange = s.weatherMinChange end
			stepperRow(tr("fe.max-min", "Max. (min)"), nil, "weatherMaxChange", 1, 1, 120, Y(950))
			if s.weatherMinChange > s.weatherMaxChange then s.weatherMinChange = s.weatherMaxChange end
		else
			note(X(60), Y(880), STABILITY_NOTES[s.weatherStability + 1])
		end
	else
		-- without the seasons' weather: the sky's clouds, as they stay all game
		local lw = textWidth(FONT_LIST, tr("fe.clouds", "Clouds"), S)
		drawText(FONT_LIST, X(170) - lw, Y(578), tr("fe.clouds", "Clouds"), WHITE, S)
		if button(CLOUD_WEATHERS[s.cloudWeather + 1], X(200), Y(566), L(744), L(38)) then
			s.cloudWeather = (s.cloudWeather + 1) % #CLOUD_WEATHERS
		end
		if s.cloudWeather == 0 then
			stepperRow(tr("fe.cover", "Cover (%)"), nil, "cloudCover", 5, 0, 100, Y(632))
		end
		note(X(60), Y(712), tr("note.the-look-of-the-sky-only-the-weathers", "The look of the sky only; the weather's effects come with the seasons."))
	end
	-- each season's weather
	drawText(FONT_BUTTON, X(1000), Y(130), tr("fe.weather", "Weather"), s.seasons ~= 0 and WHITE or GREY, S)
	local rows = { { "weatherWinter", tr("season.winter", "Winter"), tr("season.about.snow-blizzards-frost-rivers-freeze-below-0", "snow, blizzards, frost; rivers freeze below 0") },
		{ "weatherSpring", tr("season.spring", "Spring"), tr("season.about.rain-and-storms-rivers-rise", "rain and storms; rivers rise") },
		{ "weatherSummer", tr("season.summer", "Summer"), tr("season.about.heatwaves-droughts-thunderstorms", "heatwaves, droughts, thunderstorms") },
		{ "weatherAutumn", tr("season.autumn", "Autumn"), tr("season.about.rain-heavy-rain-fog", "rain, heavy rain, fog") } }
	for i, row in ipairs(rows) do
		local name, label, hint = row[1], row[2], row[3]
		local y = Y(180) + (i - 1) * L(78)
		drawText(FONT_LIST, X(1000), y + L(10), label, s.seasons ~= 0 and WHITE or GREY, S)
		if button(SEVERITIES[s[name] + 1], X(1160), y, L(300), L(38), s.seasons ~= 0) then s[name] = (s[name] + 1) % 4 end
		drawText(FONT_LIST, X(1000), y + L(44), hint, GREY, S)
	end
	-- the climate and the latitude (Climate.h): the seasons' lengths, temperatures and weather
	-- from where the map lies and what is on it
	do
		local order = { -1, 10, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11 }
		local names = FE_Texts{ [-1] = trk("climate.the-maps", "The map's"), [10] = trk("climate.from-the-latitude-and-the-map", "From the latitude and the map"), [0] = trk("climate.classic-the-games-own", "Classic (the game's own)"),
			trk("climate.temperate-oceanic", "Temperate oceanic"), trk("climate.continental", "Continental"), trk("climate.mediterranean", "Mediterranean"), trk("climate.steppe", "Steppe"), trk("climate.hot-desert", "Hot desert"), trk("climate.river-oasis-annual-flood", "River oasis (annual flood)"),
			trk("climate.monsoon-dry-and-wet", "Monsoon (dry and wet)"), trk("climate.tropical-rainforest", "Tropical rainforest"), trk("climate.subarctic", "Subarctic"), [11] = trk("climate.maritime-subarctic", "Maritime subarctic") }
		local on = s.seasons ~= 0
		local y = Y(496)
		drawText(FONT_LIST, X(1000), y + L(10), tr("fe.climate", "Climate"), on and WHITE or GREY, S)
		if button(names[s.climate] or names[-1], X(1160), y, L(500), L(38), on, nil, FE_Help.idsFor(nil, "climate")) then
			local at = 1
			for k, v in ipairs(order) do if v == s.climate then at = k end end
			s.climate = order[at % #order + 1]
		end
		y = Y(544)
		drawText(FONT_LIST, X(1000), y + L(10), tr("fe.latitude", "Latitude"), on and WHITE or GREY, S)
		local big = (isShiftHeld and isShiftHeld()) and 10 or 1
		local down = stepperButton("Minus", "latitude-", X(1160), y - L(4), L(44))
		if down > 0 then
			if s.latitude < -90 then s.latitude = 47 end
			s.latitude = s.latitude - big * down
			if s.latitude < -75 then s.latitude = -99 end
		end
		local shown = s.latitude < -90 and tr("latitude.the-maps", "The map's") or s.latitude >= 0 and tr("latitude.north.degrees-n", "{degrees} N", { degrees = s.latitude }) or tr("latitude.south.degrees-s", "{degrees} S", { degrees = -s.latitude })
		centredText(FONT_LIST, shown, X(1210), y - L(4), L(400), L(44), on and WHITE or GREY)
		local up = stepperButton("Plus", "latitude+", X(1616), y - L(4), L(44))
		if up > 0 then
			if s.latitude < -90 then s.latitude = 46 end
			s.latitude = math.min(75, s.latitude + big * up)
		end
	end
	if s.seasons ~= 0 and s.weatherStability == 4 then
		-- custom: the weathers that may come in this game (as far as each season has them)
		drawText(FONT_LIST, X(1000), Y(596), tr("fe.weather-that-may-come-the-seasons-still", "Weather that may come (the seasons still decide when):"), WHITE, S)
		for w = 1, 10 do
			local x = X(1000) + ((w - 1) % 2) * L(440)
			local y = Y(628) + math.floor((w - 1) / 2) * L(46)
			local on = weatherAllowed(s, w)
			if roundButton(x, y, L(40), on, true, FE_Help.idsFor(nil, "weatherTypes"), CLOUD_WEATHERS[w + 1]) then
				s.weatherTypes = s.weatherTypes + (on and -1 or 1) * 2 ^ (w - 1)
			end
			drawText(FONT_LIST, x + L(50), y + L(12), CLOUD_WEATHERS[w + 1], on and YELLOW or WHITE, S)
		end
		-- a season none of them comes in stays clear
		local none = {}
		for season = 1, 4 do
			local any = false
			for w = 1, 10 do if SEASON_WEATHERS[season][w] and weatherAllowed(s, w) then any = true end end
			if not any then none[#none + 1] = SEASON_NAMES[season] end
		end
		if #none > 0 then
			note(X(1000), Y(864), tr("fe.none-of-them-in-seasons-clear-weather-then", "None of them in {seasons}: clear weather then.", { seasons = table.concat(none, ", ") }))
		end
	end
	-- the peasants' lodging: shown with day and night (sleep) and with the seasons (winter),
	-- side by side on one row above the cheat mode's
	if s.dayNight ~= 0 then
		switch("peasantsSleep", tr("fe.peasants-sleep-at-night", "Peasants sleep at night"), X(1000), Y(896))
	end
	if s.seasons ~= 0 then
		switch("farmersWinter", tr("fe.farmers-winter-indoors", "Farmers winter indoors"), X(1440), Y(896))
	end
	if not (s.seasons ~= 0 and s.weatherStability == 4) then
		note(X(1000), Y(600), tr("note.gentle-milder-seasons-rare-storms-harsh", "Gentle: milder seasons, rare storms. Harsh: colder winters, hotter summers, more storms, floods and droughts. Random: chosen every year.\n\nUnits in the open freeze in the cold (worse marching in snow) and can die of thirst in the heat; they are safe at their own or their allies' villages and manors. Wet and snowy ground slows them down. Lightning strikes units and sets buildings on fire, which rain puts out and snow slows. Floods damage buildings and drown units in deep water."))
	end
	-- the river currents (with the seasons) and the cheat mode side by side on the row below the
	-- peasants' (as their two switches), the cheat mode's F9 note under it
	if s.seasons ~= 0 then
		switch("riverCurrents", tr("fe.river-currents", "River currents"), X(1000), Y(962))
		-- (beside the seasons' switch: the rows here are full, below them the Back button)
		switch("fogKinds", tr("fe.fog-kinds", "Kinds of fog"), X(520), Y(444))
	end
	-- cheat mode: the F9 panel (a skirmish against the AI only, never in multiplayer)
	if skirmish.multiplayer then
		s.cheatMode = 0
	else
		switch("cheatMode", tr("fe.cheat-mode", "Cheat mode"), X(1440), Y(962))
		note(X(1440), Y(1016), tr("note.f9-time-of-day-season-weather", "F9: time of day, season, weather."), L(440))
	end
end

-- The wind (Wind.h): on or off, where it blows from, how strong, whether it veers, its effects
-- (in the skirmish table: the main chunk is at Lua's limit of 200 locals)
skirmish.windTab = function()
	-- (by windFrom + 1: 1-8 the eight main points, 9-16 the ones between them; order: round the
	-- compass, the button's steps)
	local WIND_FROM = FE_Texts{ trk("wind.from.random-mostly-westerly", "Random (mostly westerly)"), trk("wind.from.north", "North"), trk("wind.from.north-east", "North-east"), trk("wind.from.east", "East"), trk("wind.from.south-east", "South-east"), trk("wind.from.south", "South"), trk("wind.from.south-west", "South-west"), trk("wind.from.west", "West"), trk("wind.from.north-west", "North-west"),
		trk("wind.from.north-north-east", "North-north-east"), trk("wind.from.east-north-east", "East-north-east"), trk("wind.from.east-south-east", "East-south-east"), trk("wind.from.south-south-east", "South-south-east"), trk("wind.from.south-south-west", "South-south-west"), trk("wind.from.west-south-west", "West-south-west"), trk("wind.from.west-north-west", "West-north-west"), trk("wind.from.north-north-west", "North-north-west"),
		order = { 0, 1, 9, 2, 10, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15, 8, 16 } }
	local WIND_STRENGTHS = FE_Texts{ trk("wind.strength.by-the-weather", "By the weather"), trk("wind.strength.calm", "Calm"), trk("wind.strength.light", "Light"), trk("wind.strength.breeze", "Breeze"), trk("wind.strength.strong", "Strong"), trk("wind.strength.gale", "Gale") }
	local WIND_STRENGTH_NOTES = tr("note.calm-in-fog-light-in-a-heatwave-a-breeze", "Calm in fog, light in a heatwave, a breeze when clear or cloudy, fresh in rain and droughts, strong in heavy rain, gales in thunderstorms and blizzards; it rises and falls as it goes, and gusts.")
	local s = skirmish.settings
	local function switch(name, label, x, y)
		if roundButton(x, y, L(52), s[name] ~= 0, true, FE_Help.idsFor(nil, name), label) then s[name] = (s[name] ~= 0) and 0 or 1 end
		drawText(FONT_LIST, x + L(64), y + L(18), label, s[name] ~= 0 and YELLOW or WHITE, S)
	end
	local function note(x, y, text, width)
		for i, line in ipairs(wrapText(FONT_LIST, text, width or L(870))) do drawText(FONT_LIST, x, y + (i - 1) * L(22), line, GREY, S) end
	end
	panel(X(28), Y(100), L(930), L(940))
	panel(X(968), Y(100), L(930), L(940))
	switch("wind", tr("fe.wind", "Wind"), X(60), Y(124))
	note(X(60), Y(186), tr("note.the-wind-blows-over-the-land-the-same-for", "The wind blows over the land, the same for every player: the clouds, the rain and the snow, smoke and flames, the sea's waves, the grass, the banners and the trees move with it."))
	if s.wind ~= 0 then
		local lw = textWidth(FONT_LIST, tr("fe.from", "From"), S)
		drawText(FONT_LIST, X(170) - lw, Y(278), tr("fe.from", "From"), WHITE, S)
		if button(WIND_FROM[s.windFrom + 1], X(200), Y(266), L(744), L(38), nil, nil, FE_Help.idsFor(nil, "windFrom")) then
			for i, v in ipairs(WIND_FROM.order) do
				if v == s.windFrom then s.windFrom = WIND_FROM.order[i % #WIND_FROM.order + 1] break end
			end
		end
		lw = textWidth(FONT_LIST, tr("fe.strength", "Strength"), S)
		drawText(FONT_LIST, X(170) - lw, Y(344), tr("fe.strength", "Strength"), WHITE, S)
		if button(WIND_STRENGTHS[s.windStrength + 1], X(200), Y(332), L(744), L(38), nil, nil, FE_Help.idsFor(nil, "windStrength")) then
			s.windStrength = (s.windStrength + 1) % #WIND_STRENGTHS
		end
		if s.windStrength == 0 then
			note(X(60), Y(394), WIND_STRENGTH_NOTES)
		else
			note(X(60), Y(394), tr("note.about-that-strength-all-game-rising-and", "About that strength all game, rising and falling a little, with gusts."))
		end
		switch("windVeers", tr("fe.changes-direction", "Changes direction"), X(60), Y(486))
		note(X(60), Y(548), tr("note.it-veers-slowly-up-to-35-degrees-either-way", "It veers slowly, up to 35 degrees either way, faster in storms; off: it keeps its way all game."))
		switch("windEffects", tr("fe.effects-on-the-game", "Effects on the game"), X(60), Y(618))
		note(X(60), Y(680), tr("note.off-the-wind-is-only-seen", "Off: the wind is only seen."))
	end
	-- ebb and tide (Tide.h), with or without the wind
	switch("tides", tr("fe.ebb-and-tide", "Ebb and tide"), X(60), Y(780))
	note(X(60), Y(842), tr("note.the-open-sea-falls-and-rises-twice-a-day", "The open sea falls and rises twice a day, most at new and full moon (springs), least at the quarters (neaps). At low tide units wade over the flats; the rising water cuts them off; boats run aground."))
	drawText(FONT_BUTTON, X(1000), Y(130), tr("fe.effects-on-the-game", "Effects on the game"), (s.wind ~= 0 and s.windEffects ~= 0) and WHITE or GREY, S)
	note(X(1000), Y(190), tr("note.wildfires-with-the-seasons-heatwaves-and", "Wildfires (with the seasons: heatwaves and droughts) break out more often in the wind and spread faster and further, mostly downwind; they burn hotter and out sooner, set buildings alight more often, and in a strong wind throw embers well ahead of the fire.\n\nWind chill: a wind makes the cold bite (1.5 degrees in a gentle breeze, 5 in a gale): units in the open freeze sooner, most in a blizzard. In the heat it cools them a little.\n\nWithout the seasons only boats feel the wind; the rest is the look.\n\nThe trees bending in it: Options, Terrain, \"Trees in the wind\"."))
end

-- "2 Player 4 Peaks.lvl" -> "4 Peaks (2)"
local function levelTitle(level)
	return levelDisplayName(level)
end

local function openLobby(multiplayer)
	skirmish.multiplayer = multiplayer
	skirmish.lockServer = false
	if multiplayer then skirmish.settings.cheatMode = 0 end
	local levels = levelList()
	local level = levels[levelState.selected]
	if level then request("select_level", level) end
	if level ~= skirmish.level then resetSlots(level) end
	-- guests from an earlier lobby are gone
	for _, slot in ipairs(skirmish.slots) do
		if slot.type == "guest" then slot.type = "empty"; slot.guest = nil end
	end
end

-- Multiplayer host: what the guests asked for (NETSRVMSG_LOBBY_REQUEST): "slot <n>" takes a
-- position no player has, "colour <c>" and "team <t>" (0: none) change the guest's position,
-- "ready <0|1>"
skirmish.ready = {}
local function handleGuestRequests()
	for _, g in ipairs(getLobbyGuests()) do
		for _, r in ipairs(g.requests or {}) do
			local what, value = string.match(r, "^(%a+) (%d+)$")
			value = tonumber(value)
			local armyText = string.match(r, "^army ?(.*)$")
			if armyText then
				local army = {}
				for name in string.gmatch(armyText, "[^,]+") do army[#army + 1] = name end
				for _, slot in ipairs(skirmish.slots) do
					if slot.type == "guest" and slot.guest == g.id then slot.army = army end
				end
			elseif what == "slot" then
				local target = skirmish.slots[value]
				if target and (target.type == "ai" or target.type == "empty") then
					for _, other in ipairs(skirmish.slots) do
						if other.type == "guest" and other.guest == g.id then other.type = "empty"; other.guest = nil end
					end
					skirmish.slots[value] = { type = "guest", guest = g.id, colour = target.colour, team = target.team }
					skirmish.ready[g.id] = false
				end
			elseif what == "colour" and value >= 1 and value <= 8 then
				for _, slot in ipairs(skirmish.slots) do
					if slot.type == "guest" and slot.guest == g.id then slot.colour = value end
				end
			elseif what == "team" and value >= 0 and value <= 4 then
				for _, slot in ipairs(skirmish.slots) do
					if slot.type == "guest" and slot.guest == g.id then slot.team = value end
				end
			elseif what == "ready" then
				skirmish.ready[g.id] = value ~= 0
			end
		end
	end
end

-- Guest: the name of a position nobody plays, as the host sent it (in English: slotText's wire),
-- in this player's language (global: this file is at Lua's 200 locals)
function FE_HostSlotName(name)
	local base, extra = string.match(name, "^(.-)( %[.*%])$")
	base, extra = base or name, extra or ""
	if extra == " [Ministries]" then extra = " [" .. tr("fe.ministries", "Ministries") .. "]" end
	for _, key in ipairs({ "FRONT_END_CHAT_RANDOM_GENERAL", "FRONT_END_CHAT_AI_PLAYER" }) do
		local own = T(key)
		if base == trSource(own) then return own .. extra end
	end
	local saved = string.match(base, "^(.*) %(AI General%)$") -- (a saved game's lobby)
	if saved then return saved .. " (" .. tr("fe.ai-general", "AI General") .. ")" .. extra end
	return generalDisplayName(base) .. extra
end

-- Multiplayer host: the lobby as text for the guests ("level\nH|name|colour|team|ready\n...")
local lastLobbyText = nil
local function sendLobbyState()
	local valhalla = skirmish.settings.mode == 1
	-- after the title: each player's pause ("\tP<minutes>/<window>"), a Valhalla game's points ("\tV<points>", last)
	local pause = "\tP" .. skirmish.settings.pauseMinutes .. "/" .. skirmish.settings.pauseWindowMinutes
	local lines = { trSource(levelTitle(skirmish.level)) .. pause .. (valhalla and ("\tV" .. skirmish.settings.resourcePoints) or "") }
	for _, slot in ipairs(skirmish.slots) do
		local text = slotText(slot, true)
		if valhalla and (slot.type == "human" or slot.type == "guest") then
			local army = slot.type == "human" and skirmish.army or { alignment = "", list = slot.army or {} }
			text = text .. " [" .. (army.alignment == "Random" and "?" or tostring(skirmishArmyCost(army.list))) .. "]"
		end
		local kind = ({ human = "H", guest = "G", ai = "A", empty = "E" })[slot.type] or "E"
		local ready = (slot.type == "guest" and skirmish.ready[slot.guest]) and 1 or 0
		lines[#lines + 1] = kind .. "|" .. string.gsub(text, "[|\n]", " ") .. "|" .. (slot.colour or 0) .. "|" .. (slot.team or 0) .. "|" .. ready
	end
	local text = table.concat(lines, "\n")
	if text ~= lastLobbyText then
		lastLobbyText = text
		request("lobby_state", text)
	end
end

-- Multiplayer host: where the game is offered. The local network always; each matchmaking
-- service that is signed in (Nakama, plugins) when ticked ("chosen": the choice stays for the
-- session, kept by the program).
local function offerRow(x, y)
	drawText(FONT_LIST, x, y + L(4), tr("fe.offer-on", "Offer on:"), WHITE, S)
	x = x + L(80)
	local services = getMatchmakingServices()
	for _, s in ipairs(services) do
		local ready = s.state == "ready"
		local isLocal = s.id == "local"
		local on = isLocal or (ready and s.chosen)
		if roundButton(x, y, L(22), on, ready and not isLocal, FE_Help.idsFor(nil, "offer"), s.title) then
			local ids = {}
			for _, o in ipairs(services) do
				if o.id ~= "local" and (o.chosen ~= (o.id == s.id)) then ids[#ids + 1] = o.id end
			end
			request("host_offer", table.concat(ids, ","))
		end
		local label = s.title
		if not ready then label = label .. " (" .. s.stateLabel .. ")" end
		drawText(FONT_LIST, x + L(28), y + L(4), label, ready and YELLOW or GREY, S)
		if hovered(x, y, L(28) + textWidth(FONT_LIST, label, S), L(22)) and s.text ~= "" then
			drawText(FONT_LIST, X(28), y - L(22), s.text, GREY, S)
		end
		x = x + L(48) + textWidth(FONT_LIST, label, S)
	end
end

---------------------------------------------------------------------------- Valhalla armies
-- The lobby's Army Enlistment (WKB.exe's Armies tab): an alignment (the five and Random), the
-- companies it may enlist (Companies.cpp), filtered by weapon platform, enlisted against the
-- Resource Points (each one's RESOURCE_POINT_COST; a company may be enlisted more than once).
-- At the start each enlisted company's PLAYER_START_SEQUENCE runs on the player (";v" in the
-- slots). Random: an alignment and an army picked at random within the points, at the start.
local ALIGNMENT_KEYS = { ["Pagan"] = "PAGAN", ["Pagan Renaissance"] = "PAGAN_RENAISSANCE", ["Renaissance"] = "RENAISSANCE",
	["Imperial Renaissance"] = "IMPERIAL_RENAISSANCE", ["Imperial"] = "IMPERIAL", ["Random"] = "RANDOM" }
local PLATFORM_FILTERS = { { "ALL", nil }, { "HI", "Heavy Infantry" }, { "LI", "Light Infantry" },
	{ "HC", "Heavy Cavalry" }, { "LC", "Light Cavalry" }, { "MISC", "Miscellaneous" } }
local companyList, companyAlignments = nil, nil
local function companies()
	if not companyList then
		companyList, companyAlignments = getCompanies()
	end
	return companyList, companyAlignments
end
local function companyByName(name)
	for i, c in ipairs(companies()) do if c.name == name then return c, i end end
end
local function availableTo(c, alignment)
	for _, a in ipairs(c.alignments) do if a == alignment then return true end end
	return false
end
local function armyCost(list)
	local total = 0
	for _, name in ipairs(list) do local c = companyByName(name); total = total + (c and c.cost or 0) end
	return total
end
-- the army a "Random" alignment gets: a random one of the five, then random companies of it
-- while the points last
local function randomArmy(budget)
	local list, aligns = companies()
	local choices = {}
	for _, a in ipairs(aligns) do if a ~= "Random" then choices[#choices + 1] = a end end
	if #choices == 0 then return {} end
	local alignment = choices[math.random(#choices)]
	local army, left = {}, budget
	for _ = 1, 200 do
		local affordable = {}
		for _, c in ipairs(list) do if availableTo(c, alignment) and c.cost > 0 and c.cost <= left then affordable[#affordable + 1] = c end end
		if #affordable == 0 then break end
		local c = affordable[math.random(#affordable)]
		army[#army + 1] = c.name
		left = left - c.cost
	end
	return army
end

skirmish.army = { alignment = "Pagan", list = {} }
local armyState = { companies = { selected = 1, scroll = 0 }, chosen = { selected = 1, scroll = 0 },
	platform = 1, saveName = { text = "" }, saved = { selected = 1, scroll = 0 } }

-- army: { alignment, list }; budget: the Resource Points; returns whether the army changed
local function armyPanel(army, budget)
	local list, aligns = companies()
	local changed = false
	local spent = armyCost(army.list)
	-- the alignments
	panel(X(20), Y(88), L(408), L(260))
	for i, a in ipairs(aligns) do
		local key = "FRONT_END_ARMIES_ALIGNMENT_" .. (ALIGNMENT_KEYS[a] or "RANDOM")
		if button(T(key), X(28), Y(96) + (i - 1) * L(40), L(392), L(34), true, army.alignment == a, FE_Help.idsFor(nil, "alignment")) and army.alignment ~= a then
			army.alignment = a
			-- the companies the new alignment can't have go
			local kept = {}
			for _, name in ipairs(army.list) do
				local c = companyByName(name)
				if c and availableTo(c, a) then kept[#kept + 1] = name end
			end
			army.list = kept
			changed = true
		end
	end
	-- the weapon platforms
	panel(X(20), Y(356), L(408), L(260))
	for i, f in ipairs(PLATFORM_FILTERS) do
		if button(T("FRONT_END_ARMIES_WEAPON_PLATFORM_" .. f[1]), X(28), Y(364) + (i - 1) * L(40), L(392), L(34), true, armyState.platform == i, FE_Help.idsFor(nil, "platform")) then
			armyState.platform = i
		end
	end
	-- the points left
	panel(X(20), Y(624), L(408), L(60))
	local left = budget - spent
	local pointsText = string.gsub(T("FRONT_END_ARMIES_RESOURCE_POINTS"), "%%d", tostring(left))
	centredText(FONT_BUTTON, pointsText, X(20), Y(624), L(408), L(60), left < 0 and 0xFF5050FF or YELLOW)
	-- the companies of the alignment and platform
	local shown, rows = {}, {}
	local isRandom = army.alignment == "Random"
	for _, c in ipairs(list) do
		local platform = PLATFORM_FILTERS[armyState.platform][2]
		if not isRandom and availableTo(c, army.alignment) and (platform == nil or c.platform == platform) then
			shown[#shown + 1] = c
			rows[#rows + 1] = { c.title .. "  (" .. c.cost .. ")", c.cost <= left and WHITE or GREY }
		end
	end
	drawText(FONT_BUTTON, X(440), Y(90), T("FRONT_END_ARMIES_COMPANIES"), WHITE, S)
	panel(X(436), Y(118), L(560), L(500))
	local activated = listBox(armyState.companies, rows, X(438), Y(120), L(556), L(496), FE_Help.idsFor(nil, "companies"))
	local sel = shown[armyState.companies.selected]
	if isRandom then
		centredText(FONT_LIST, T("FRONT_END_ARMIES_ALIGNMENT_RANDOM"), X(436), Y(330), L(560), L(30), GREY)
	end
	-- the chosen units
	drawText(FONT_BUTTON, X(1008), Y(90), T("FRONT_END_ARMIES_CHOSEN_UNITS"), WHITE, S)
	panel(X(1004), Y(118), L(460), L(500))
	local chosenRows = {}
	for _, name in ipairs(army.list) do
		local c = companyByName(name)
		chosenRows[#chosenRows + 1] = (c and c.title or name) .. "  (" .. (c and c.cost or 0) .. ")"
	end
	local disbandNow = listBox(armyState.chosen, chosenRows, X(1006), Y(120), L(456), L(496), FE_Help.idsFor(nil, "chosen"))
	-- Enlist (or a double click on a company), Disband (or a double click on a chosen one)
	local canEnlist = sel ~= nil and sel.cost <= left
	if (button(T("FRONT_END_ARMIES_ENLIST"), X(436), Y(626), L(272), L(30), canEnlist) or activated) and canEnlist then
		army.list[#army.list + 1] = sel.name
		changed = true
	end
	if (button(T("FRONT_END_ARMIES_DISBAND"), X(1004), Y(626), L(272), L(30), #army.list > 0) or disbandNow) and army.list[armyState.chosen.selected] then
		table.remove(army.list, armyState.chosen.selected)
		armyState.chosen.selected = math.max(1, math.min(armyState.chosen.selected, #army.list))
		changed = true
	end
	-- the selected company: its picture, unit type, cost and description
	panel(X(1476), Y(88), L(430), L(596))
	if sel then
		if sel.thumbnail ~= "" then drawImage(sel.thumbnail, X(1491), Y(98), L(128), L(128)) end
		local ty = Y(100)
		for _, line in ipairs(wrapText(FONT_BUTTON, sel.title, L(260))) do
			drawText(FONT_BUTTON, X(1630), ty, line, YELLOW, S)
			ty = ty + L(24)
		end
		drawText(FONT_LIST, X(1630), ty + L(4), (string.gsub(T("FRONT_END_ARMIES_UNIT_TYPE"), "%%s", sel.unitType)), WHITE, S)
		drawText(FONT_LIST, X(1630), ty + L(24), string.gsub(T("FRONT_END_ARMIES_RESOURCE_POINTS"), "%%d", tostring(sel.cost)), WHITE, S)
		ty = Y(240)
		for _, line in ipairs(wrapText(FONT_LIST, sel.description, L(400))) do
			drawText(FONT_LIST, X(1491), ty, line, WHITE, S)
			ty = ty + L(18)
		end
	end
	-- Save Army (under the name typed) and Load Army (from the list of saved ones)
	panel(X(20), Y(692), L(1886), L(300))
	drawText(FONT_LIST, X(30), Y(700), T("FRONT_END_SAVE_GAME_FILENAME"), WHITE, S)
	textField(armyState.saveName, X(30), Y(720), L(400), L(28), "\\/:*?\"<>|", 40)
	if button(T("FRONT_END_ARMIES_SAVE_ARMY"), X(440), Y(720), L(200), L(28), armyState.saveName.text ~= "" and (#army.list > 0 or isRandom)) then
		saveArmy(armyState.saveName.text, army.alignment .. "\n" .. table.concat(army.list, "\n"))
	end
	local saved = listArmies()
	panel(X(660), Y(700), L(600), L(284))
	local load = listBox(armyState.saved, saved, X(662), Y(702), L(596), L(280), FE_Help.idsFor(nil, "saved"))
	if (button(T("FRONT_END_ARMIES_LOAD_ARMY"), X(1270), Y(720), L(200), L(28), #saved > 0) or load) and saved[armyState.saved.selected] then
		local text = loadArmy(saved[armyState.saved.selected])
		local lines = {}
		for line in string.gmatch(text .. "\n", "(.-)\n") do if line ~= "" then lines[#lines + 1] = line end end
		if #lines > 0 then
			army.alignment = lines[1]
			army.list = {}
			for i = 2, #lines do if companyByName(lines[i]) then army.list[#army.list + 1] = lines[i] end end
			armyState.saveName.text = saved[armyState.saved.selected]
			changed = true
		end
	end
	return changed
end

function skirmishArmyCost(list) return armyCost(list) end

-- An army as the slots carry it: ";v<company>,<company>,..." (Random: picked now)
local function armySlotField(army, budget)
	local list = army.list
	if army.alignment == "Random" then list = randomArmy(budget) end
	if #list == 0 then return "" end
	return ";v" .. table.concat(list, ",")
end
-- the companies of an army (Random: picked now)
function armySlotList(army, budget)
	if army.alignment == "Random" then return randomArmy(budget) end
	return army.list
end
local function armyReady(army)
	return army ~= nil and (army.alignment == "Random" or #army.list > 0)
end

-- The lobby's start checks (WKB.exe 0x75e390): the players at the positions, whether they all
-- share one team, and what stops the start (nil: nothing)
function lobbyPlayerCount()
	local n = 0
	for _, slot in ipairs(skirmish.slots) do if slot.type ~= "empty" then n = n + 1 end end
	return n
end
function lobbyAllOnOneTeam()
	local team = nil
	for _, slot in ipairs(skirmish.slots) do
		if slot.type ~= "empty" then
			local t = slot.team or 0
			if t == 0 then return false end -- no team: on its own
			if team and t ~= team then return false end
			team = t
		end
	end
	return team ~= nil and lobbyPlayerCount() > 1
end
-- the island maps the AI Generals can't play (the exe's two names)
local NO_AI_MAPS = { ["3 player 3 isles.lvl"] = true, ["4 player four islands.lvl"] = true }
function lobbyStartProblem()
	if not skirmish.level then return T("FRONT_END_SETTINGS_MUST_SELECT_MAP") end
	-- a multiplayer host: a guest still downloads the host's map (or hasn't said it has it)
	local mapWaiting = getMapWaiting()
	if mapWaiting ~= "" then return mapWaiting end
	local file = string.lower(string.match(skirmish.level, "([^\\/]+)$") or skirmish.level)
	if NO_AI_MAPS[file] then
		for _, slot in ipairs(skirmish.slots) do
			if slot.type == "ai" then return T("FRONT_END_CHAT_AI_NOT_SUPPORTED") end
		end
	end
	local seen = {}
	for _, slot in ipairs(skirmish.slots) do
		if slot.type ~= "empty" and slot.colour then
			if seen[slot.colour] then return T("FRONT_END_CHAT_DUPLICATE_COLOURS") end
			seen[slot.colour] = true
		end
	end
	return nil
end

-- the lobby's rename dialog (over everything, the lobby under it blocked)
function lobbyRenameDialog()
	local slots = skirmish.slots
	if skirmish.renaming then
		local saved = mouse.blocked
		mouse.blocked = skirmish.mouseWasBlocked
		local slot = slots[skirmish.renaming]
		local w, h = L(720), L(270)
		local x, y = X(960) - w / 2, (H - h) / 2
		drawRect(0, 0, W, H, DIM)
		goldFrame(x, y, w, h)
		centredText(FONT_BUTTON, T("FRONT_END_CHAT_RENAME_LABEL"), x, y + L(44), w, L(30), WHITE)
		local entered = textField(skirmish.renameField, x + L(50), y + L(100), w - L(100), L(32), nil, 40)
		local name = string.match(skirmish.renameField.text, "^%s*(.-)%s*$")
		if button(T("FRONT_END_BUTTON_OK"), X(960) - L(150), y + h - L(70), L(141), L(26)) or entered then
			-- (an empty name: the player's own again)
			if slot then slot.name = name ~= "" and name or nil end
			skirmish.renaming = nil
		elseif button(T("FRONT_END_BUTTON_CANCEL"), X(960) + L(9), y + h - L(70), L(141), L(26)) then
			skirmish.renaming = nil
		end
		mouse.blocked = saved
	end
end

local function drawLobby(multiplayer)
	skirmish.mouseWasBlocked = mouse.blocked
	if skirmish.renaming then mouse.blocked = true end
	if multiplayer then handleGuestRequests() end
	title(T(multiplayer and "FRONT_END_MAIN_MENU_MULTIPLAYER" or "FRONT_END_LOBBY_TITLE_SKIRMISH"))
	local labels = { T("FRONT_END_LOBBY_CHAT"), T("FRONT_END_LOBBY_SETTINGS"), tr("fe.seasons-weather", "Seasons & Weather"), tr("fe.wind-tides", "Wind & Tides") }
	-- Valhalla: the Army Enlistment tab
	local valhalla = skirmish.settings.mode == 1
	if valhalla then labels[5] = T("FRONT_END_LOBBY_ARMIES") elseif skirmish.tab == 5 then skirmish.tab = 1 end
	skirmish.tab = tabs(labels, skirmish.tab, X(8), Y(50), L(30))
	panel(X(8), Y(80), L(1907), L(988), true)
	if skirmish.tab == 1 then playersTab() elseif skirmish.tab == 3 then weatherTab()
	elseif skirmish.tab == 4 then skirmish.windTab()
	elseif skirmish.tab == 5 then armyPanel(skirmish.army, skirmish.settings.resourcePoints)
	else settingsTab() end
	-- agent control: who has it on, on every tab, in every lobby (the host's list)
	if multiplayer then
		local agents = getAgentPlayers()
		if #agents > 0 then
			drawText(FONT_LIST, X(24), Y(1040), tr("fe.agent-agent-control-on-for-names", "[AGENT] Agent control on for: {names}", { names = table.concat(agents, ", ") }), YELLOW, S)
		end
	end
	local humans = 0
	local canStart = skirmish.level ~= nil
	for _, slot in ipairs(skirmish.slots) do
		if slot.type == "human" then humans = humans + 1 end
		-- a guest who left can't play, and every guest has to be ready
		if slot.type == "guest" and not (guestById(slot.guest) and skirmish.ready[slot.guest]) then canStart = false end
	end
	canStart = canStart and humans == 1
	-- Valhalla: every human player has an army (WKB.exe's "All players must enlist armies")
	if valhalla then
		local enlisted = true
		for _, slot in ipairs(skirmish.slots) do
			if slot.type == "human" and not armyReady(skirmish.army) then enlisted = false end
			if slot.type == "guest" and not (slot.army and #slot.army > 0) then enlisted = false end
		end
		if not enlisted then
			canStart = false
			drawText(FONT_LIST, X(1170), Y(1036), T("FRONT_END_CHAT_ARMIES_NOT_ENLISTED"), 0xFF5050FF, S)
		end
	end
	-- every guest needs a position, or watches (spectators allowed, up to their number); the
	-- others are too many: the original asks to start and kick them
	local excess = {}
	if multiplayer then
		local unplaced = {}
		for _, g in ipairs(getLobbyGuests()) do
			local placed = false
			for _, slot in ipairs(skirmish.slots) do if slot.type == "guest" and slot.guest == g.id then placed = true end end
			if not placed then unplaced[#unplaced + 1] = g.id end
		end
		local s = skirmish.settings
		-- (through a relay nobody watches as a guest: the unplaced are turned away)
		local watching = (s.allowSpectators ~= 0 and s.spectatorMode == 0) and math.min(12, s.maxSpectators) or 0
		for i = watching + 1, #unplaced do excess[#excess + 1] = unplaced[i] end
		sendLobbyState()
		offerRow(X(28), Y(1033))
	end
	-- WKB.exe's start checks (0x75e390), in its order: the ones that stop the start are shown
	-- here; the last three are asked when Start is pressed
	local problem = lobbyStartProblem()
	if problem then
		canStart = false
		drawText(FONT_LIST, X(1170), Y(1036), problem, 0xFF5050FF, S)
	end
	if button(T("FRONT_END_CHAT_START"), X(770), Y(1032), L(182), L(24), canStart) then
		local function go()
			for _, id in ipairs(excess) do request("kick_guest", tostring(id)) end
			ministrySettingsFromSlots()
			settingsRequests()
			skirmish.armyField = valhalla and armySlotField(skirmish.army, skirmish.settings.resourcePoints) or ""
			slotsRequest()
			request(multiplayer and "start_multiplayer" or "start", skirmish.level)
		end
		local function tooMany() if #excess > 0 then confirm(T("FRONT_END_CHAT_TOO_MANY_PLAYERS"), go) else go() end end
		local function sameTeam() if lobbyAllOnOneTeam() then confirm(T("FRONT_END_CHAT_ALL_ON_SAME_TEAM"), tooMany) else tooMany() end end
		if lobbyPlayerCount() == 1 then confirm(T("FRONT_END_CHAT_SINGLE_PLAYER_GAME"), sameTeam) else sameTeam() end
	end
	if button(T("FRONT_END_BUTTON_BACK"), X(970), Y(1032), L(182), L(24)) then
		Screens[multiplayer and "mphost" or "skirmish"].onEscape()
	end
	mouse.blocked = skirmish.mouseWasBlocked
	lobbyRenameDialog()
end

Screens.skirmish = {
	background = sunsetBackground,
	open = function() openLobby(false) end,
	draw = function() drawLobby(false) end,
	onEscape = function() pop() end,
}

-- Multiplayer host: the skirmish lobby with the guests who joined and the chat
Screens.mphost = {
	background = sunsetBackground,
	open = function()
		openLobby(true); lastLobbyText = nil
		-- the host checks joining guests' mods with this while the lobby is open
		request("skirmish_setting", "modPolicy=" .. skirmish.settings.modPolicy)
		request("skirmish_setting", "buildPolicy=" .. skirmish.settings.buildPolicy)
		request("skirmish_setting", "allowAgents=" .. skirmish.settings.allowAgents)
	end,
	draw = function() drawLobby(true) end,
	onEscape = function() request("stop_hosting"); pop() end,
}

-- Multiplayer guest: the host's lobby and the chat, until the host starts; the guest can take a
-- free position, change its colour and say it is ready
local mpGuestReady = false

-- the host's map, when this computer lacks it or has another of that name (NetMaps.h): asked
-- once (Download, Cancel: leaves the lobby), then its progress; a failed download says why
-- the guest's map download (one table: the main chunk is at Lua's 200 locals)
local mpMap = { dialog = nil, opened = nil }
function mpMap.megabytes(bytes) return string.format("%.1f MB", bytes / 1048576) end
function mpMap.update()
	local md = getMapDownload()
	-- (Esc closed the question: as Cancel)
	if mpMap.dialog == "ask" and not dialog and md.state == "ask" then
		mpMap.dialog = nil
		request("map_cancel")
		return md
	end
	-- (the host chose another map meanwhile: the question goes)
	if mpMap.dialog and md.state ~= mpMap.dialog and dialog == mpMap.opened then
		dialog = nil
		mpMap.dialog = nil
	end
	if md.state == "ask" and not dialog then
		mpMap.dialog = "ask"
		dialog = { text = tr("fe.to-play-on-this-host-you-need-to-download", "To play on this host you need to download the map {map} ({size}).", { map = md.title, size = mpMap.megabytes(md.bytes) }),
			buttons = {
				{ tr("fe.download", "Download"), function() dialog = nil; mpMap.dialog = nil; request("map_download") end },
				{ T("FRONT_END_BUTTON_CANCEL"), function() dialog = nil; mpMap.dialog = nil; request("map_cancel") end },
			} }
		mpMap.opened = dialog
	elseif md.state == "failed" and not dialog then
		mpMap.dialog = "failed"
		dialog = { text = tr("fe.the-hosts-map-map-could-not-be-downloaded", "The host's map {map} could not be downloaded: {reason}", { map = md.title, reason = md.error }),
			buttons = { { T("FRONT_END_BUTTON_OK"), function() dialog = nil; mpMap.dialog = nil; request("map_cancel") end } } }
		mpMap.opened = dialog
	end
	return md
end
Screens.mpguest = {
	background = sunsetBackground,
	draw = function()
		title(T("FRONT_END_MAIN_MENU_MULTIPLAYER"))
		panel(X(8), Y(80), L(1907), L(988), true)
		local status = getLobbyStatus()
		local refused = string.match(status, "^refused:(.*)$")
		local joining, relay = getJoining()
		local to = relay and tr("fe.the-spectator-relay-address", "the spectator relay {address}", { address = joining }) or joining
		local statusText = (status == "connected" or status == "seats") and tr("fe.connected-as-name", "Connected as {name}", { name = getPlayerName() })
			or (status == "connecting") and tr("fe.connecting-to-address", "Connecting to {address} ...", { address = to })
			or refused and (relay and tr("fe.the-spectator-relay-turned-you-away-reason", "The spectator relay turned you away: {reason}", { reason = refused }) or tr("fe.the-host-turned-you-away-reason", "The host turned you away: {reason}", { reason = refused }))
			or (status == "notfound") and tr("fe.the-address-of-address-isnt-found", "The address of {address} isn't found", { address = to })
			or tr("fe.no-connection-to-address", "No connection to {address}", { address = to })
		drawText(FONT_TEXT, X(28), Y(92), statusText, (status == "lost" or status == "notfound" or refused) and 0xFF6060FF or WHITE, S)
		local md = mpMap.update()
		if md.state == "downloading" then
			local pct = md.bytes > 0 and math.floor(100 * md.done / md.bytes) or 0
			drawText(FONT_LIST, X(960), Y(98), tr("fe.downloading-the-hosts-map-map-percent-done", "Downloading the host's map {map}: {percent}% ({done} of {size})", { map = md.title, percent = pct, done = mpMap.megabytes(md.done), size = mpMap.megabytes(md.bytes) }), YELLOW, S)
		end
		local state = getLobbyState()
		local lines = {}
		for line in string.gmatch(state .. "\n", "(.-)\n") do lines[#lines + 1] = line end
		-- a Valhalla game: the host's Resource Points after the title ("<map>\tV<points>")
		local valhallaPoints = lines[1] and tonumber(string.match(lines[1], "\tV(%d+)$"))
		-- each player's pause in the host's game ("\tP<minutes>/<window>")
		local pauseMinutes, pauseWindow = string.match(lines[1] or "", "\tP(%d+)/(%d+)")
		if lines[1] then lines[1] = FE_Help.mapName((string.gsub(lines[1], "\t.*$", ""))) end
		if not valhallaPoints then mpGuestArmyOpen = false end
		panel(X(20), Y(130), L(930), L(870))
		-- agent control: who has it on (the host's list)
		local agents = getAgentPlayers()
		if #agents > 0 then
			drawText(FONT_LIST, X(28), Y(1010), tr("fe.agent-agent-control-on-for-names", "[AGENT] Agent control on for: {names}", { names = table.concat(agents, ", ") }), YELLOW, S)
		end
		if status == "seats" then
			-- the game is running: a place an AI plays or whose human left, or watching
			drawText(FONT_TEXT, X(32), Y(140), lines[1] or "", YELLOW, S)
			drawText(FONT_LIST, X(32), Y(180), tr("fe.choose-a-place-in-the-game", "Choose a place in the game:"), WHITE, S)
			local row, watch, relay = 0, 0, nil
			for i = 2, #lines do
				local kind, name, colour, team, id = string.match(lines[i], "^(%a)|(.-)|(%d+)|(%d+)|(%d+)$")
				if kind == "A" or kind == "D" then
					local ry = Y(210) + row * L(26)
					row = row + 1
					if hovered(X(28), ry, L(900), L(24)) then
						drawImage(ART.listRollover, X(28), ry, L(900), L(22))
						if mouse.released then request("take_seat", id) end
					end
					drawImage(colourSwatch(tonumber(colour)), X(36), ry + L(4), L(36), L(14))
					drawText(FONT_LIST, X(84), ry + L(2), (kind == "A" and FE_HostSlotName(name) or name) .. "  (" .. (kind == "A" and tr("fe.ai-general", "AI General") or tr("fe.left-the-game", "left the game")) .. ")", YELLOW, S)
				end
				local n = string.match(lines[i], "^S|(%d+)$")
				if n then watch = tonumber(n) end
				local relayAddress, relayGame, relayKey = string.match(lines[i], "^R|(.-)|(.-)|(.*)$")
				if relayAddress then relay = { address = relayAddress, game = relayGame, key = relayKey } end
			end
			if row == 0 then drawText(FONT_LIST, X(32), Y(210), tr("fe.no-place-is-free", "No place is free."), GREY, S) end
			if watch > 0 then
				if button(tr("fe.watch-the-game", "Watch the game"), X(32), Y(940), L(300), L(28)) then request("take_seat", "0") end
				drawText(FONT_LIST, X(350), Y(946), trn("fe.spectator-places-free", "{n} spectator place free", "{n} spectator places free", watch), GREY, S)
			elseif relay then
				-- the host sends its spectators to a relay: this game's id there, a few minutes late
				if button(tr("fe.watch-through-the-relay", "Watch through the relay"), X(32), Y(940), L(300), L(28), true, nil, FE_Help.idsFor(nil, "watch-relay")) then
					request("watch_relay", relay.address .. "\t" .. relay.game .. "\t" .. relay.key)
				end
				drawText(FONT_LIST, X(350), Y(946), tr("fe.the-game-is-shown-some-time-late-address", "The game is shown some time late ({address})", { address = relay.address }), GREY, S)
			end
		elseif state ~= "" then
			drawText(FONT_TEXT, X(32), Y(140), lines[1] or "", YELLOW, S)
			drawText(FONT_LIST, X(32), Y(180), "#  " .. T("FRONT_END_CHAT_PLAYER"), WHITE, S)
			drawText(FONT_LIST, X(640), Y(180), T("FRONT_END_CHAT_COLOUR"), WHITE, S)
			drawText(FONT_LIST, X(760), Y(180), T("FRONT_END_CHAT_TEAM"), WHITE, S)
			-- a free position (an AI or nobody) is taken by a click; the guest's own colour and team
			-- change by a click on them (the host's lobby does it)
			local me = getPlayerName()
			for i = 2, #lines do
				local kind, name, colour, team, ready = string.match(lines[i], "^(%a)|(.-)|(%d+)|(%d+)|?(%d*)$")
				if kind then
					local ry = Y(200) + (i - 2) * L(22)
					-- (an agent-controlled guest's name carries " [AGENT]")
					local mine = kind == "G" and (name == me or name == me .. " [AGENT]")
					local free = kind == "A" or kind == "E"
					if mine then mpGuestReady = ready == "1" end
					if free and hovered(X(28), ry, L(600), L(22)) then
						drawImage(ART.listRollover, X(28), ry, L(600), L(20))
						if mouse.released then request("lobby_request", "slot " .. (i - 1)) end
					end
					local c = mine and 0xFFFFC070 or (kind == "H" or kind == "G") and 0xFF80FF80 or (kind == "E" and GREY or YELLOW)
					drawText(FONT_LIST, X(32), ry, (i - 1) .. "  " .. (free and FE_HostSlotName(name) or name), c, S)
					if kind ~= "E" then
						drawImage(colourSwatch(tonumber(colour)), X(644), ry + L(1), L(36), L(14))
						if mine and hovered(X(640), ry, L(44), L(16)) and mouse.released then
							request("lobby_request", "colour " .. ((tonumber(colour) % 8) + 1))
						end
						if mine and hovered(X(756), ry, L(48), L(16)) then
							drawImage(ART.listRollover, X(756), ry, L(48), L(18))
							if mouse.released then request("lobby_request", "team " .. ((tonumber(team) + 1) % 5)) end
						end
						drawText(FONT_LIST, X(770), ry, tonumber(team) > 0 and team or "-", WHITE, S)
					end
					if kind == "G" then
						drawText(FONT_LIST, X(830), ry, ready == "1" and tr("fe.ready", "ready") or "", 0xFF80FF80, S)
					end
				end
			end
			if pauseMinutes then
				drawText(FONT_LIST, X(32), Y(950), pauseMinutes == "0" and tr("fe.pausing-is-off-in-this-game-the-speed-is", "Pausing is off in this game; the speed is fixed.")
					or tr("fe.each-player-may-pause-minutes-min-in-every", "Each player may pause {minutes} min in every {window} min of game time; the speed is fixed.", { minutes = pauseMinutes, window = pauseWindow }), WHITE, S)
			end
			drawText(FONT_LIST, X(32), Y(980), tr("fe.click-a-free-position-to-take-it-your", "Click a free position to take it, your colour or team to change it."), GREY, S)
		elseif status == "connected" then
			drawText(FONT_LIST, X(32), Y(140), tr("fe.waiting-for-the-host", "Waiting for the host ..."), GREY, S)
		end
		-- Valhalla: the guest's own army (Army Enlistment), sent to the host as it changes
		if mpGuestArmyOpen and valhallaPoints then
			panel(X(8), Y(80), L(1907), L(940), true)
			if armyPanel(skirmish.army, valhallaPoints) or not mpGuestArmySent then
				local list = skirmish.army.alignment == "Random" and armySlotList(skirmish.army, valhallaPoints) or skirmish.army.list
				request("lobby_request", "army " .. table.concat(list, ","))
				mpGuestArmySent = true
			end
		else
			chatPanel(X(960), Y(130), L(942), L(870))
		end
		if valhallaPoints and button(T("FRONT_END_LOBBY_ARMIES"), X(469), Y(1032), L(182), L(24)) then
			mpGuestArmyOpen = not mpGuestArmyOpen
			mpGuestArmySent = false
		end
		-- Ready: the host starts once every guest is
		if button(mpGuestReady and tr("fe.not-ready-2", "Not ready") or tr("fe.ready-2", "Ready"), X(669), Y(1032), L(182), L(24), status == "connected" and state ~= "" and md.state == "") then
			request("lobby_request", "ready " .. (mpGuestReady and 0 or 1))
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(869), Y(1032), L(182), L(24)) then request("leave_lobby", "Back") end
	end,
	onEscape = function() request("leave_lobby", "Esc") end,
}

-- Campaigns ----------------------------------------------------------------------------
-- A campaign is a campaign.json (Campaign.h; the RE repo's docs/engine/campaign-json.md):
-- Kingmaker, converted from the original's Campaigns\Kingmaker.cam and WKB.exe's province table
-- (0x8c0268), or a mod's Campaigns\<id>\campaign.json. Its nodes are the provinces (missions):
-- the level, the region image and its top-left corner on the map image, the marker's place, the
-- neighbours, the AI Generals' tiers and the text keys. getCampaign gives it as a table; here
-- each node also gets key (its id), x, y (the region's corner) and mx, my (the marker).
local campaign = { id = "Kingmaker", defs = {}, profile = nil, data = nil, selected = nil, list = { selected = 0, scroll = 0 }, name = { text = "" } }
function campaign.definition(id)
	id = id or campaign.id
	if campaign.defs[id] == nil then
		local def = getCampaign(id)
		if def then
			def.byId = {}
			def.map = def.map or {}
			local mw, mh = (def.map.size or {})[1] or 1600, (def.map.size or {})[2] or 1236
			def.map.w, def.map.h = mw, mh
			for i, n in ipairs(def.nodes) do
				n.key, n.index = n.id, i
				-- (a node with no place on the map: one under the other, down its middle)
				local at = (n.region and n.region.at) or n.label or { mw / 2, (i - 0.5) * mh / #def.nodes }
				local label = n.label or at
				n.x, n.y, n.mx, n.my = at[1], at[2], label[1], label[2]
				def.byId[n.id] = n
			end
			def.start = def.start or {}
		end
		campaign.defs[id] = def or false
	end
	return campaign.defs[id] or nil
end
-- a new campaign's start options (the original's Starting Resources and Advances, at most 3
-- each), from the campaign's "start.defaults"
campaign.start = {}
function campaign.resetStart()
	local def = campaign.definition()
	local d = (def and def.start.defaults) or {}
	campaign.start = {}
	for _, k in ipairs({ "food", "wood", "gold", "pagan", "imperial", "renaissance" }) do campaign.start[k] = d[k] or 0 end
end

-- the start options' panel: a row per option with its stepper
local function campaignStartOptions(x, y, w)
	panel(x, y, w, L(470))
	drawText(FONT_TEXT, x + L(16), y + L(12), T("FRONT_END_CAMPAIGN_STARTING_RESOURCES"), YELLOW, S)
	local rows = {
		{ "food", "FRONT_END_CAMPAIGN_STARTING_FOOD", 100, 0, 10000 },
		{ "wood", "FRONT_END_CAMPAIGN_STARTING_WOOD", 100, 0, 10000 },
		{ "gold", "FRONT_END_CAMPAIGN_STARTING_GOLD", 50, 0, 10000 },
		{ "pagan", "FRONT_END_CAMPAIGN_PAGAN_ADVANCE", 1, 0, 3 },
		{ "imperial", "FRONT_END_CAMPAIGN_IMPERIAL_ADVANCE", 1, 0, 3 },
		{ "renaissance", "FRONT_END_CAMPAIGN_RENAISSANCE_ADVANCE", 1, 0, 3 },
	}
	local s = campaign.start
	for i, r in ipairs(rows) do
		local ry = y + L(56) + (i - 1) * L(66)
		drawText(FONT_LIST, x + L(16), ry + L(14), T(r[2]), WHITE, S)
		local bx = x + w - L(230)
		local down = stepperButton("Minus", "campaign_" .. r[1] .. "-", bx, ry, L(44), FE_Help.idsFor(nil, "start-options"))
		if down > 0 then s[r[1]] = math.max(r[4], s[r[1]] - r[3] * down) end
		centredText(FONT_LIST, tostring(math.floor(s[r[1]])), bx + L(48), ry, L(130), L(44), WHITE)
		local up = stepperButton("Plus", "campaign_" .. r[1] .. "+", bx + L(182), ry, L(44), FE_Help.idsFor(nil, "start-options"))
		if up > 0 then s[r[1]] = math.min(r[5], s[r[1]] + r[3] * up) end
	end
end

-- The nodes that can be attacked. Conquest (Kingmaker): the first one, then the neighbours of
-- the conquered ones and the nodes they unlock; chapters: the first node not yet won, in order.
-- Either way a node's "requires" must all be won.
local function campaignState()
	local def = campaign.definition()
	local conquered, attackable = {}, {}
	if not def then return conquered, attackable end
	for _, key in ipairs((campaign.data and campaign.data.conquered) or {}) do conquered[key] = true end
	-- branching (step 17.11): the nodes the outcomes won with lead to, with their flags (Campaign.h)
	if def.kind == "branching" then
		for _, id in ipairs(campaign.profile and getCampaignAvailable(campaign.profile) or {}) do attackable[id] = true end
		return conquered, attackable
	end
	local function met(n)
		for _, r in ipairs(n.requires or {}) do
			if not conquered[r] then return false end
		end
		return true
	end
	if def.kind == "chapters" then
		for _, n in ipairs(def.nodes) do
			if not conquered[n.id] then
				if met(n) then attackable[n.id] = true end
				break
			end
		end
		return conquered, attackable
	end
	local any = false
	for _, n in ipairs(def.nodes) do
		if conquered[n.id] then
			any = true
			for _, list in ipairs({ n.neighbours or {}, n.unlocks or {} }) do
				for _, k in ipairs(list) do
					local m = def.byId[k]
					if m and not conquered[k] and met(m) then attackable[k] = true end
				end
			end
		end
	end
	if not any then attackable[def.first] = true end
	return conquered, attackable
end

-- The AI Generals of every node, fixed for the whole campaign by the profile's seed, as
-- WKB.exe's 0x63a870 deals them (RE repo docs/re/campaign-comparison.md): the campaign's story
-- generals first ("generals.story", in order: Kingmaker's nine - Grayhame in Angland, Roland in
-- Aquilos, Ignis in Liguriensis, Marjoria in Rusland, Wendlyna in Valakia, Alexandros in Akaia
-- or Ryetia, Zinerva, Sir Piter and Vlad each on one of a few provinces), each on its node (one
-- of its nodes drawn when it names several) at its place or a free one, then every other place
-- a general of its tier drawn from the rest, no general twice while there are others.
-- Returns node id -> { blueprint or false per place }.
campaign.dealt = { seed = nil, id = nil, levels = nil }
function campaign.campaignGenerals()
	local seed = (campaign.data and campaign.data.seed) or 1
	if campaign.dealt.seed == seed and campaign.dealt.id == campaign.id and campaign.dealt.levels then return campaign.dealt.levels end
	-- a small generator of its own, so the deal doesn't depend on Lua's math.random
	local state = math.floor(seed) % 2147483648
	local function rand(n)
		state = (state * 1103515245 + 12345) % 2147483648
		return math.floor(state / 65536) % math.max(1, n)
	end
	local def = campaign.definition()
	local levels = {}
	if not def then return levels end
	for _, n in ipairs(def.nodes) do
		local places = {}
		for k = 1, #(n.generals or {}) do places[k] = false end
		levels[n.id] = places
	end
	local story, byBlueprint = {}, {}
	local storyList = (def.generals and def.generals.story) or {}
	for _, s in ipairs(storyList) do story[s.general] = true end
	for _, g in ipairs(generals()) do byBlueprint[g.blueprint] = g end
	-- a story general on a place of its node: a given place, or a free one at random (one of the
	-- general's tier first)
	local function place(blueprint, id, at)
		local places = levels[id]
		if not places or not byBlueprint[blueprint] or #places == 0 then return end
		if at then
			if not places[at] then places[at] = blueprint end
			return
		end
		local tiers, free, fitting = def.byId[id].generals or {}, {}, {}
		for k = 1, #places do
			if not places[k] then
				free[#free + 1] = k
				if tiers[k] == byBlueprint[blueprint].category then fitting[#fitting + 1] = k end
			end
		end
		local from = #fitting > 0 and fitting or free
		if #from > 0 then places[from[rand(#from) + 1]] = blueprint end
	end
	for _, s in ipairs(storyList) do
		local nodes = s.nodes
		place(s.general, #nodes > 1 and nodes[rand(#nodes) + 1] or nodes[1], s.place)
	end
	-- the rest: by tier, each general once while the tier has unused ones
	local pools = {}
	for _, g in ipairs(generals()) do
		if not story[g.blueprint] then
			pools[g.category] = pools[g.category] or {}
			table.insert(pools[g.category], g.blueprint)
		end
	end
	local used = {}
	for _, n in ipairs(def.nodes) do
		local tiers = n.generals or {}
		for k, b in ipairs(levels[n.id]) do
			if not b then
				local pool = pools[tiers[k]] or {}
				local unused = {}
				for _, g in ipairs(pool) do if not used[g] then unused[#unused + 1] = g end end
				local from = #unused > 0 and unused or pool
				if #from > 0 then
					local g = from[rand(#from) + 1]
					used[g] = true
					levels[n.id][k] = g
				end
			end
		end
	end
	campaign.dealt = { seed = seed, id = campaign.id, levels = levels }
	return levels
end

-- Starts a node: the player at the first position, the node's AI Generals (the campaign's deal)
-- after, the other positions empty
function campaign.startNode(prov)
	local deal = campaign.campaignGenerals()[prov.id] or {}
	local parts = { "H;c1" }
	local tiers = prov.generals or { "VETERAN" }
	for i = 1, math.max(#tiers, 1) do
		local b = deal[i]
		parts[#parts + 1] = (b and ("A:" .. b) or "A") .. ";c" .. (i + 1)
	end
	for _ = 1, 8 do parts[#parts + 1] = "E" end
	request("slots", table.concat(parts, "|"))
	request("campaign_play", campaign.profile .. "|" .. prov.id)
	request("start", prov.level)
end

-- Step 17.11: a node's intro and outro, and a new campaign's intro, as steps played one after
-- the other (campaign.json "intro"/"outro", Campaign.h): a text in a box with OK, a video, or a
-- cinematic level (played in campaign mode with its mission; it wins nothing, and the campaign
-- map goes on when it ends). Plays the node after its intro; after a win, the outcome's outro.
campaign.steps = {}
function campaign.play(prov)
	local steps = {}
	for _, s in ipairs(prov.intro or {}) do steps[#steps + 1] = s end
	steps[#steps + 1] = { node = prov }
	campaign.playing, campaign.wasWon = prov.id, false
	for _, k in ipairs((campaign.data and campaign.data.conquered) or {}) do
		if k == prov.id then campaign.wasWon = true end
	end
	campaign.steps = steps
	campaign.nextStep()
end
function campaign.nextStep()
	local s = table.remove(campaign.steps, 1)
	if not s then return end
	print("Campaign step: " .. (s.node and ("node " .. s.node.id) or s.video and ("video " .. s.video) or s.level and ("level " .. s.level .. " " .. (s.mission or ""))
		or ("text " .. campaign.nodeText(s, "title"))))
	if s.node then
		campaign.startNode(s.node)
	elseif s.video then
		request("campaign_video", s.video)
		campaign.nextStep()
	elseif s.level then
		request("slots", "H;c1|E|E|E|E|E|E|E")
		request("campaign_cinematic", campaign.profile .. "|" .. (campaign.playing or "") .. "|" .. s.level .. "|" .. (s.mission or ""))
		request("start", s.level)
	else
		campaign.story = s
	end
end
-- the campaign map opened again: after a cinematic level the steps go on; after a node won for the
-- first time, its outro (the outcome's own, else the node's)
function campaign.resume()
	local def = campaign.definition()
	if not def or not campaign.data then campaign.steps, campaign.playing = {}, nil; return end
	if #campaign.steps > 0 then campaign.nextStep(); return end
	local id = campaign.playing
	campaign.playing = nil
	local node = id and def.byId[id]
	if not node or campaign.wasWon then return end
	local won = false
	for _, k in ipairs(campaign.data.conquered or {}) do if k == id then won = true end end
	if not won then return end
	local outcome = (campaign.data.outcomes or {})[id] or ""
	local o = node.outcomes and (node.outcomes[outcome] or node.outcomes["*"])
	local outro = (o and o.outro) or node.outro
	if outro then
		for _, s in ipairs(outro) do campaign.steps[#campaign.steps + 1] = s end
		campaign.nextStep()
	end
end

-- The profiles of the chosen campaign (profiles from before campaign.json are Kingmaker's), kept
-- until one is made or deleted
function campaign.profiles()
	if not campaign.profileList or campaign.profileListId ~= campaign.id then
		local list = {}
		for _, name in ipairs(getCampaignProfiles()) do
			local p = getCampaignProfile(name)
			if p and (p.campaign or "Kingmaker") == campaign.id then list[#list + 1] = name end
		end
		campaign.profileList, campaign.profileListId = list, campaign.id
	end
	return campaign.profileList
end

Screens.campaign = {
	background = sunsetBackground,
	open = function()
		campaign.list.selected = 0; campaign.name.text = ""; campaign.profileList = nil
		campaign.resetStart()
	end,
	draw = function()
		local def = campaign.definition()
		title(T("FRONT_END_CAMPAIGN_TITLE") .. ((def and campaign.id ~= "Kingmaker") and (": " .. campaign.nodeText(def, "name")) or ""))
		-- the campaign: Kingmaker, or one a mod brings (shown when there are several)
		local ids = getCampaigns()
		if #ids > 1 then
			local at = 1
			for i, id in ipairs(ids) do if id == campaign.id then at = i end end
			local d = campaign.definition(ids[at])
			if button("< " .. (d and campaign.nodeText(d, "name") or ids[at]) .. " >", X(20), Y(570), L(520), L(30)) then
				campaign.id = ids[at % #ids + 1]
				campaign.list.selected, campaign.profileList = 0, nil
				campaign.resetStart()
			end
		end
		local profiles = campaign.profiles()
		local x, w = X(560), L(800)
		panel(x, Y(90), w, L(600))
		local activated = listBox(campaign.list, profiles, x + L(2), Y(92), w - L(4), L(596), FE_Help.idsFor(nil, "list"))
		local chosen = profiles[campaign.list.selected]
		drawText(FONT_TEXT, x, Y(710), T("FRONT_END_CAMPAIGN_ENTER_CAMPAIGN_NAME"), WHITE, S)
		local entered = textField(campaign.name, x, Y(740), w, L(32), FILE_NAME_REFUSED, 40)
		-- a new campaign's start options (the original's), left of the list, where the campaign has them
		local options = def and def.start.options
		if options then campaignStartOptions(X(20), Y(90), L(520)) end
		local start = nil
		if options then
			start = { population = skirmish.settings.populationLimit }
			for k, v in pairs(campaign.start) do start[k] = v end
		end
		local function begin(name)
			campaign.profile, campaign.profileList = name, nil
			campaign.brief = def ~= nil and def.brief ~= nil
			-- the campaign's own intro (step 17.11), before the brief
			campaign.steps, campaign.playing, campaign.story = {}, nil, nil
			for _, s in ipairs((def and def.intro) or {}) do campaign.steps[#campaign.steps + 1] = s end
			push("campaignmap")
		end
		local name = string.match(campaign.name.text, "^%s*(.-)%s*$")
		if (button(T("FRONT_END_CAMPAIGN_NEW"), x, Y(800), L(250), L(30), name ~= "" and def ~= nil) or entered) and name ~= "" and def then
			if createCampaignProfile(name, start, campaign.id) then
				begin(name)
			else
				dialog = { text = string.format(T("FRONT_END_CAMPAIGN_OVERWRITE_PROFILE"), name), buttons = {
					{ T("FRONT_END_DIALOG_BUTTON_YES"), function()
						dialog = nil
						deleteCampaignProfile(name)
						createCampaignProfile(name, start, campaign.id)
						begin(name)
					end },
					{ T("FRONT_END_DIALOG_BUTTON_NO"), function() dialog = nil end },
				} }
			end
		end
		if (button(T("FRONT_END_CAMPAIGN_LOAD"), x + L(275), Y(800), L(250), L(30), chosen ~= nil) or activated) and chosen then
			campaign.profile = chosen
			campaign.steps, campaign.playing, campaign.story = {}, nil, nil
			push("campaignmap")
		end
		if button(T("DIALOG_BUTTON_DELETE"), x + L(550), Y(800), L(250), L(30), chosen ~= nil) then
			confirm(T("DIALOG_BUTTON_DELETE") .. " '" .. chosen .. "'?", function() deleteCampaignProfile(chosen); campaign.profileList = nil end)
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(869), Y(1032), L(182), L(24)) then pop() end
	end,
}

local TIER_TEXT = { CONSCRIPT = "FRONT_END_CHAT_AI_CONSCRIPT", VETERAN = "FRONT_END_CHAT_AI_VETERAN", ELITE = "FRONT_END_CHAT_AI_ELITE" }

-- A province's text: Language.txt writes its line breaks as a backslash and n
function campaign.text(key)
	return (string.gsub(T(key), "\\n", "\n"))
end
-- A campaign's or a node's text: its "<field>Key" from Language.txt, else its own "<field>"
-- (a mod's campaign may write its text in campaign.json), else the node's id for a name
function campaign.nodeText(n, field)
	if n[field .. "Key"] then return campaign.text(n[field .. "Key"]) end
	return n[field] or (field == "name" and n.id) or ""
end

-- A province's AI Generals as the panel lists them: { name, tier, alignment }
function campaign.provinceGenerals(prov)
	local list = {}
	local tiers = prov.generals or {}
	local deal = campaign.campaignGenerals()[prov.id] or {}
	generals()
	for k, tier in ipairs(tiers) do
		local g = deal[k] and generalsByBlueprint[deal[k]]
		list[#list + 1] = { name = g and g.name or "?", tier = T(TIER_TEXT[tier] or tier), alignment = g and g.alignment or "" }
	end
	return list
end

-- A box of lines in the middle of the screen with an OK button: the story brief of a new
-- campaign. Returns whether it was closed.
function campaign.campaignBox(w, h, draw)
	local x, y = math.floor((W - w) / 2), math.floor((H - h) / 2)
	drawRect(0, 0, W, H, 0x80000000)
	goldFrame(x, y, w, h)
	draw(x, y, w, h)
	return button(T("BUTTON_OK"), x + (w - L(150)) / 2, y + h - L(55), L(150), L(35))
		or isKeyPressed("Return") or isKeyPressed("Keypad Enter")
end

-- The campaign map (WKB.exe's AddOn_Button_Map, 0x74d730), in wkbai's layout (the whole map
-- beside a panel) with the original's behaviour: the conquered provinces drawn with their region
-- image; Campaign_Target on the provinces that can be attacked; Campaign_Location on the chosen
-- province only, blinking 5 times and then staying; the province's name at the mouse and the
-- attack cursor over one that can be attacked. The panel shows the province under the mouse,
-- or the chosen one (name, bonus, description, its Enemy Generals): wkbai's choice where the
-- original opens a review box on a right-click. Conquered provinces can be played again (their
-- scripts give the bonus once). A new campaign starts with the story brief and Angland chosen.
Screens.campaignmap = {
	background = seaBackground,
	open = function()
		campaign.data = campaign.profile and getCampaignProfile(campaign.profile) or nil
		campaign.selected, campaign.selectedAt = nil, 0
		if campaign.data then campaign.id = campaign.data.campaign or "Kingmaker" end
		local def = campaign.definition()
		if not def then campaign.data = nil end
		if campaign.data and #(campaign.data.conquered or {}) == 0 then
			campaign.selected = def.byId[def.first]
			campaign.selectedAt = getTime()
		end
		-- (step 17.11) the steps going on, or a won node's outro; a node to play (test runs)
		campaign.resume()
		if campaign.pendingPlay and def and campaign.data then
			local n = def.byId[campaign.pendingPlay]
			campaign.pendingPlay = nil
			if n then campaign.play(n) end
		end
	end,
	draw = function()
		if not campaign.data then pop(); return end
		local def = campaign.definition()
		local conquered, attackable = campaignState()
		local modal = campaign.brief or campaign.story ~= nil
		local savedBlocked = mouse.blocked
		if modal then mouse.blocked = true end
		-- the map, as large as it fits left of the panel
		-- (the campaign's map image: Kingmaker's Orbis_Map.tga, 1600 x 1236; without one, a panel
		-- with the nodes' markers and names)
		local mapW, mapH = def.map.w, def.map.h
		local boxW, boxH = L(1300), H - Y(70) - L(20)
		local k = math.min(boxW / mapW, boxH / mapH)
		local mx, my = X(20) + (boxW - mapW * k) / 2, Y(70)
		if def.map.image then drawImage(def.map.image, mx, my, mapW * k, mapH * k)
		else panel(mx, my, mapW * k, mapH * k) end
		drawFrame(mx, my, mapW * k, mapH * k, PANEL_BORDER, L(2))
		-- the province under the mouse: by its region image's alpha, or near its marker
		local hoveredProv = nil
		if hovered(mx, my, mapW * k, mapH * k) then
			local ux, uy = (mouse.x - mx) / k, (mouse.y - my) / k
			for _, prov in ipairs(def.nodes) do
				local img = prov.region and prov.region.image
				if img then
					if imageAlpha(img, math.floor(ux - prov.x), math.floor(uy - prov.y)) > 128 then hoveredProv = prov end
				elseif (ux - prov.mx) ^ 2 + (uy - prov.my) ^ 2 < (L(32) / k) ^ 2 then hoveredProv = prov end
			end
		end
		if hoveredProv and mouse.released then
			if campaign.selected ~= hoveredProv then campaign.selectedAt = getTime() end
			campaign.selected = hoveredProv
		end
		for _, prov in ipairs(def.nodes) do
			local img = prov.region and prov.region.image
			if conquered[prov.key] and img then
				local w, h = imageSize(img)
				drawImage(img, mx + prov.x * k, my + prov.y * k, w * k, h * k)
			end
			if not def.map.image then
				drawText(FONT_LIST, mx + prov.mx * k + L(34), my + prov.my * k - fontHeight(FONT_LIST, S) / 2, campaign.nodeText(prov, "name"),
					conquered[prov.key] and 0xFF80FF80 or 0xFF9CE6F0, S)
			end
		end
		for _, prov in ipairs(def.nodes) do
			if attackable[prov.key] then
				local size = L(56)
				drawImage("Interface\\FrontEnd\\Campaign_Target.tga", mx + prov.mx * k - size / 2, my + prov.my * k - size / 2, size, size * 0.89)
			end
		end
		-- the chosen province: blinking 5 times (200 ms on, 200 ms off), then staying
		local sel = campaign.selected
		local since = getTime() - (campaign.selectedAt or 0)
		if sel and (since >= 2 or math.floor(since / 0.2) % 2 == 0) then
			local size = L(40)
			drawImage("Interface\\FrontEnd\\Campaign_Location.tga", mx + sel.mx * k - size / 2, my + sel.my * k - size / 2, size, size)
		end

		-- the panel: the campaign, then the province under the mouse or the one chosen
		local px, pw = X(1340), L(560)
		title(T("FRONT_END_CAMPAIGN_TITLE") .. ": " .. campaign.profile)
		panel(px, Y(70), pw, H - Y(70) - L(70), true)
		local items = campaign.data.items or {}
		local y = Y(84)
		local function line(font, text, colour)
			for _, l in ipairs(wrapText(font, text, pw - L(32))) do
				if y + fontHeight(font, S) > H - L(164) then return end
				drawText(font, px + L(16), y, l, colour or WHITE, S)
				y = y + fontHeight(font, S)
			end
		end
		local count = 0
		for _ in pairs(conquered) do count = count + 1 end
		line(FONT_LIST, count .. " / " .. #def.nodes, YELLOW)
		-- a branching campaign whose branch has come to its end (step 17.11)
		if def.kind == "branching" and count > 0 and next(attackable) == nil then
			line(FONT_LIST, tr("fe.campaign-name-the-end", "{campaign}: {name} - the end", { campaign = T("FRONT_END_CAMPAIGN_TITLE"), name = campaign.nodeText(def, "name") }), 0xFF80FF80)
		end
		-- the carried-over resources, population and Advances (the original's panel)
		local function item(...)
			for _, name in ipairs({ ... }) do if items[name] then return math.floor(items[name]) end end
			return 0
		end
		local function label(key)
			local text = string.gsub(string.gsub(T(key), "%s*%(.-%)", ""), "^Starting%s+", "")
			return text
		end
		line(FONT_LIST, string.format("%s %d   %s %d   %s %d   %s %d", label("FRONT_END_CAMPAIGN_STARTING_FOOD"), item("Food", "FOOD"),
			label("FRONT_END_CAMPAIGN_STARTING_WOOD"), item("Wood", "WOOD"), label("FRONT_END_CAMPAIGN_STARTING_GOLD"), item("Gold", "GOLD"),
			label("FRONT_END_SETTINGS_POPULATION_LIMIT"), item("Total Population Count")), 0xFFE6E6E6)
		line(FONT_LIST, string.format("%s %d   %s %d   %s %d", label("FRONT_END_CAMPAIGN_PAGAN_ADVANCE"), item("Pagan Tech Level"),
			label("FRONT_END_CAMPAIGN_IMPERIAL_ADVANCE"), item("Imperial Tech Level"), label("FRONT_END_CAMPAIGN_RENAISSANCE_ADVANCE"), item("Renaissance Tech Level")), 0xFFE6E6E6)
		y = y + L(16)
		local prov = (not modal and hoveredProv) or campaign.selected
		if prov then
			line(FONT_BUTTON, campaign.nodeText(prov, "name"), 0xFF9CE6F0)
			y = y + L(6)
			if conquered[prov.key] then line(FONT_LIST, tr("fe.conquered", "Conquered"), 0xFF80FF80) end
			for _, g in ipairs(campaign.provinceGenerals(prov)) do
				line(FONT_LIST, g.name .. " (" .. g.tier .. (g.alignment ~= "" and (", " .. g.alignment) or "") .. ")", YELLOW)
			end
			y = y + L(10)
			if prov.bonusKey or prov.bonus then
				line(FONT_LIST, T("FRONT_END_CAMPAIGN_CONQUER_THIS_PROVINCE"), WHITE)
				line(FONT_LIST, campaign.nodeText(prov, "bonus"), 0xFF80FF80)
				y = y + L(10)
			end
			line(FONT_LIST, campaign.nodeText(prov, "description"), 0xFFE6E6E6)
		end
		FE_StartPausedSwitch(px + L(16), H - L(156), L(44))
		-- what Start plays, so it is clear while the panel shows another province
		if sel then
			drawText(FONT_LIST, px + L(20), H - L(102), T("FRONT_END_CAMPAIGN_START") .. ": " .. campaign.nodeText(sel, "name"), 0xFF9CE6F0, S)
		end
		local canStart = sel ~= nil and (attackable[sel.key] == true or conquered[sel.key] == true)
		if button(T("FRONT_END_CAMPAIGN_START"), px + L(20), H - L(56), L(250), L(30), canStart) then
			campaign.play(sel)
		end
		if button(T("FRONT_END_BUTTON_BACK"), px + pw - L(270), H - L(56), L(250), L(30)) then pop() end
		mouse.blocked = savedBlocked

		-- the province's name at the mouse, and the attack cursor over one that can be attacked
		if hoveredProv and not modal then
			local text = campaign.nodeText(hoveredProv, "name")
			local tw, th = textWidth(FONT_LIST, text, S), fontHeight(FONT_LIST, S)
			local tx = math.min(mouse.x + L(16), W - tw - L(12))
			local ty = math.min(mouse.y + L(24), H - th - L(8))
			drawRect(tx - L(5), ty - L(3), tw + L(10), th + L(6), 0xE0101010)
			drawFrame(tx - L(5), ty - L(3), tw + L(10), th + L(6), 0xFF5A7A8C, 1)
			drawText(FONT_LIST, tx, ty, text, 0xFF9CE6F0, S)
			if attackable[hoveredProv.key] then menuCursor = "Interface\\C_Attack.tga" end
		end

		-- a text step of an intro or outro (step 17.11): its title, its picture and its text in the
		-- box; OK goes on with the next step
		-- (test runs: a text step goes on by itself after a second)
		if campaign.story and isCampaignTest() then
			campaign.storyAt = campaign.storyAt or getTime()
			if getTime() - campaign.storyAt > 1 then
				campaign.story, campaign.storyAt = nil, nil
				campaign.nextStep()
			end
		end
		if campaign.story then
			local st = campaign.story
			if campaign.campaignBox(math.floor(W * 0.75), math.floor(H * 0.75), function(x, by, w, h)
				local ty = by + L(30)
				local heading = campaign.nodeText(st, "title")
				if heading ~= "" then
					centredText(FONT_BUTTON, heading, x, ty, w, L(40), 0xFF9CE6F0)
					ty = ty + L(56)
				end
				if st.image then
					local iw, ih = imageSize(st.image)
					if iw and iw > 0 then
						local k = math.min((w - L(128)) / iw, (h * 0.4) / ih, 1)
						drawImage(st.image, x + (w - iw * k) / 2, ty, iw * k, ih * k)
						ty = ty + ih * k + L(16)
					end
				end
				for _, l in ipairs(wrapText(FONT_TEXT, campaign.nodeText(st, "text"), w - L(128))) do
					if ty + fontHeight(FONT_TEXT, S) > by + h - L(70) then break end
					drawText(FONT_TEXT, x + L(64), ty, l, 0xFFE6E6E6, S)
					ty = ty + fontHeight(FONT_TEXT, S)
				end
			end) then
				campaign.story = nil
				campaign.nextStep()
			end
		-- a new campaign: the story brief, in a box three quarters of the screen
		elseif campaign.brief then
			if campaign.campaignBox(math.floor(W * 0.75), math.floor(H * 0.75), function(x, by, w, h)
				local ty = by + L(30)
				for _, l in ipairs(wrapText(FONT_TEXT, campaign.nodeText(def.brief or {}, "text"), w - L(128))) do
					if ty + fontHeight(FONT_TEXT, S) > by + h - L(70) then break end
					drawText(FONT_TEXT, x + L(64), ty, l, 0xFFE6E6E6, S)
					ty = ty + fontHeight(FONT_TEXT, S)
				end
			end) then campaign.brief = false end
		end
	end,
	-- Esc closes the brief first (and an intro's or outro's text: the next step)
	onEscape = function()
		if campaign.story then campaign.story = nil; campaign.nextStep()
		elseif campaign.brief then campaign.brief = false
		else pop() end
	end,
}

-- AI General Editor --------------------------------------------------------------------
-- As the original's IDD_ADDON_GENERAL_CREATION (positions of its 640 x 480 dialog): a portrait,
-- the general's name and background, and the AI stats (0 ... 100) the Kingmaker AI reads for a
-- "player designed" general. Saved as a PLAYER "<name> Kingmaker" in the user folder's
-- Warrior Kings Game Set\AI Generals, which the game set links.

local GE_MILITARY = {
	{ "Economic - Military AI Stat", { "ECONOMIC", "MILITARY" } },
	{ "Raiding - Siege AI Stat", { "RAIDING", "SIEGE" } },
	{ "Pagan - Tech - Imperial AI Stat", { "PAGAN", "RENAISSANCE", "IMPERIAL" } },
	{ "Infantry - Cavalry AI Stat", { "INFANTRY", "CAVALRY" } },
	{ "Heavy - Light AI Stat", { "HEAVY", "LIGHT" } },
	{ "Leadership AI Stat", { "LEADERSHIP" } },
	{ "Fervour AI Stat", { "FERVOUR" } },
}
local GE_DIPLOMATIC = {
	{ "Toady - Neutral - Arrogant AI Stat", { "TOADY", "NEUTRAL", "ARROGANT" } },
	{ "Diplomatic Frequency AI Stat", { "DIPLOMATIC_FREQUENCY" } },
	{ "Greediness AI Stat", { "GREEDINESS" } },
	{ "Treachery AI Stat", { "TREACHERY" } },
	{ "Pride AI Stat", { "PRIDE" } },
	{ "Friendliness AI Stat", { "FRIENDLINESS" } },
	{ "Chattiness AI Stat", { "CHATTINESS" } },
}
local GE_CATEGORIES = { "CONSCRIPT", "VETERAN", "ELITE" }
local GE_ALIGNMENTS = { "Pagan", "Renaissance", "Imperial",
	names = FE_Texts{ trk("path.pagan", "Pagan"), trk("path.renaissance", "Renaissance"), trk("path.imperial", "Imperial") } }

local editor = { name = FE_Texts{ text = "", hint = trk("fe.type-the-generals-name", "Type the general's name") },
	background = FE_Texts{ text = "", hint = trk("fe.the-generals-story-shown-in-the-skirmish", "The general's story, shown in the skirmish lobby (optional)") },
	stats = {}, portrait = 1, category = 2, alignment = 2, editing = 0 }

local function editorPortraits()
	local list = {}
	for _, f in ipairs(listDataFiles("Interface\\FrontEnd\\Portraits")) do
		local lower = string.lower(f)
		if string.sub(lower, -4) == ".tga" and lower ~= "locked general.tga" and lower ~= "random general.tga" then
			list[#list + 1] = "Interface\\FrontEnd\\Portraits\\" .. f
		end
	end
	return list
end

local function customGenerals()
	local list = {}
	for _, g in ipairs(getGenerals()) do if g.custom then list[#list + 1] = g end end
	return list
end

-- A new general (all stats in the middle), or the custom general g
local function editorLoad(g)
	editor.stats = {}
	for _, st in ipairs(GE_MILITARY) do editor.stats[st[1]] = 50 end
	for _, st in ipairs(GE_DIPLOMATIC) do editor.stats[st[1]] = 50 end
	editor.name.text, editor.background.text = "", ""
	editor.portrait, editor.category, editor.alignment = 1, 2, 2
	if not g then return end
	editor.name.text = g.name
	editor.background.text = g.biography or ""
	for item, v in pairs(g.stats or {}) do
		for k in pairs(editor.stats) do if string.lower(k) == string.lower(item) then editor.stats[k] = v end end
	end
	for i, c in ipairs(GE_CATEGORIES) do if c == g.category then editor.category = i end end
	for i, a in ipairs(GE_ALIGNMENTS) do if a == g.alignment then editor.alignment = i end end
	for i, path in ipairs(editorPortraits()) do if string.lower(path) == string.lower(g.portrait or "") then editor.portrait = i end end
end

Screens.generaleditor = {
	background = sunsetBackground,
	open = function() editor.editing = 0; editorLoad(nil) end,
	draw = function()
		-- the original dialog's coordinates
		local function px(x) return X(960 + (x - 320) * 2.25) end
		local function py(y) return Y(y * 2.25) end
		local function pl(v) return L(v * 2.25) end
		title(T("FRONT_END_GENERAL_CREATION_TITLE"))
		panel(px(4), py(34), pl(632), pl(436), true)

		-- portrait
		local portraits = editorPortraits()
		editor.portrait = math.max(1, math.min(editor.portrait, #portraits))
		if portraits[editor.portrait] then drawImage(portraits[editor.portrait], px(10), py(90), pl(150), pl(200)) end
		drawFrame(px(10), py(90), pl(150), pl(200), PANEL_BORDER, L(2))
		if button("<", px(10), py(294), pl(40), pl(20), #portraits > 1, nil, FE_Help.idsFor(nil, "portrait")) then editor.portrait = (editor.portrait - 2) % #portraits + 1 end
		if button(">", px(120), py(294), pl(40), pl(20), #portraits > 1, nil, FE_Help.idsFor(nil, "portrait")) then editor.portrait = editor.portrait % #portraits + 1 end
		centredText(FONT_LIST, editor.portrait .. " / " .. #portraits, px(50), py(294), pl(70), pl(20), WHITE)

		-- name
		drawText(FONT_LIST, px(10), py(40), T("FRONT_END_GENERAL_CREATION_NAME"), WHITE, S)
		local nameField = textField(editor.name, px(10), py(58), pl(150), pl(24), FILE_NAME_REFUSED, 32)

		-- category, alignment, random
		-- (each says what it sets: a bare "Veteran" and "Renaissance" read as nothing, the user 2026-11-24)
		if button(tr("fe.tier-tier", "Tier: {tier}", { tier = T(TIER_TEXT[GE_CATEGORIES[editor.category]] or GE_CATEGORIES[editor.category]) }), px(10), py(320), pl(150), pl(22)) then
			editor.category = editor.category % #GE_CATEGORIES + 1
		end
		if button(tr("fe.path-path", "Path: {path}", { path = GE_ALIGNMENTS.names[editor.alignment] }), px(10), py(346), pl(150), pl(22), nil, nil, FE_Help.idsFor(nil, "alignment")) then
			editor.alignment = editor.alignment % #GE_ALIGNMENTS + 1
		end
		if button(T("FRONT_END_GENERAL_CREATION_RANDOM"), px(10), py(372), pl(150), pl(22)) then
			for k in pairs(editor.stats) do editor.stats[k] = math.random(0, 100) end
			editor.portrait = math.random(math.max(1, #portraits))
		end

		-- the stats: a slider each, its labels under it
		local function column(list, x, heading)
			drawText(FONT_LIST, px(x), py(40), T("FRONT_END_GENERAL_CREATION_" .. heading), 0xFF9CE6F0, S)
			for i, st in ipairs(list) do
				local y = 58 + (i - 1) * 45
				local v = editor.stats[st[1]] or 50
				local pos = slider("ge" .. st[1], v / 100, px(x), py(y), pl(200), true, pl(20), FE_Help.idsFor(nil, list == GE_MILITARY and "military" or "diplomatic"))
				editor.stats[st[1]] = math.floor(pos * 100 + 0.5)
				local labels = st[2]
				local lh = fontHeight(FONT_LIST, S)
				for li, key in ipairs(labels) do
					local text = T("FRONT_END_GENERAL_CREATION_" .. key)
					local w = textWidth(FONT_LIST, text, S)
					local tx = px(x)
					if #labels == 1 then tx = px(x) + (pl(200) - w) / 2
					elseif li == #labels then tx = px(x) + pl(200) - w
					elseif li > 1 then tx = px(x) + (pl(200) - w) / 2 end
					drawText(FONT_LIST, tx, py(y + 21), text, WHITE, S)
				end
				drawText(FONT_LIST, px(x + 205), py(y + 4), tostring(editor.stats[st[1]]), YELLOW, S)
			end
		end
		column(GE_MILITARY, 164, "MILITARY_BEHAVIOUR")
		column(GE_DIPLOMATIC, 399, "DIPLOMATIC_BEHAVIOUR")

		-- the generals made before: pick one to change it
		local custom = customGenerals()
		local current = custom[editor.editing]
		-- (its own text, not New AI General's: the button next to Delete is that one)
		if button(current and current.name or (#custom > 0 and tr("fe.your-generals-count", "Your generals ({count})", { count = #custom }) or tr("fe.your-generals-none-yet", "Your generals: none yet")),
				px(174), py(375), pl(200), pl(22), #custom > 0) then
			editor.editing = (editor.editing + 1) % (#custom + 1)
			editorLoad(custom[editor.editing])
		end
		if button(T("DIALOG_BUTTON_DELETE"), px(399), py(375), pl(95), pl(22), current ~= nil) then
			confirm(T("DIALOG_BUTTON_DELETE") .. " '" .. current.name .. "'?", function()
				deleteAIGeneral(current.name)
				generalsByBlueprint = nil
				editor.editing = 0
				editorLoad(nil)
			end)
		end
		if button(T("FRONT_END_GENERAL_CREATION_NEW_GENERAL"), px(504), py(375), pl(95), pl(22)) then
			editor.editing = 0
			editorLoad(nil)
		end

		-- background
		-- (its label beside the field, not at the panel's edge)
		drawText(FONT_LIST, px(174) - textWidth(FONT_LIST, T("FRONT_END_GENERAL_CREATION_BACKGROUND"), S) - L(10), py(409),
			T("FRONT_END_GENERAL_CREATION_BACKGROUND"), WHITE, S)
		textField(editor.background, px(174), py(405), pl(425), pl(25), nil, 200)

		local testSave = editor.testSave
		if testSave then
			editor.testSave = nil
			editor.name.text = testSave
			for k in pairs(editor.stats) do editor.stats[k] = math.random(0, 100) end
		end
		local name = string.match(editor.name.text, "^%s*(.-)%s*$")
		if button(T("FRONT_END_GENERAL_CREATION_SAVE_GENERAL"), px(90), py(440), pl(220), pl(25), name ~= "") or testSave then
			local ok = saveAIGeneral({ name = name, category = GE_CATEGORIES[editor.category], alignment = GE_ALIGNMENTS[editor.alignment],
				portrait = portraits[editor.portrait] or "", background = editor.background.text, stats = editor.stats })
			generalsByBlueprint = nil
			notice = { text = ok and (name .. ": " .. T("FRONT_END_BUTTON_SAVE")) or tr("fe.could-not-save-name", "Could not save \"{name}\"", { name = name }), until_ = getTime() + 2.5 }
			for i, g in ipairs(customGenerals()) do if g.name == name then editor.editing = i end end
		end
		if button(T("FRONT_END_BUTTON_BACK"), px(330), py(440), pl(220), pl(25)) then pop() end
	end,
}

-- Multiplayer --------------------------------------------------------------------------

-- Multiplayer host, a saved game: its human players, each taken by the host, a guest (the one of
-- the same name joins it by itself) or, when nobody takes it, an AI General
mpLoad = { save = nil, humans = {}, list = { selected = 1, scroll = 0 }, guestList = { selected = 0, scroll = 0 } }
local lastSavedLobbyText = nil
Screens.mpload = {
	background = sunsetBackground,
	open = function()
		mpLoad.humans = getSaveGameHumans(mpLoad.save or "")
		for _, h in ipairs(mpLoad.humans) do h.who = nil end
		mpLoad.list.selected = 1
		lastSavedLobbyText = nil
		request("select_level", mpLoad.save)
	end,
	draw = function()
		title(T("FRONT_END_MAIN_MENU_MULTIPLAYER") .. ": " .. stripExtension(mpLoad.save or ""))
		panel(X(8), Y(80), L(1907), L(988), true)
		local guests = getLobbyGuests()
		local humans = mpLoad.humans
		local function guestOf(who)
			if type(who) ~= "string" or string.sub(who, 1, 1) ~= "G" then return nil end
			return guestById(tonumber(string.sub(who, 2)))
		end
		-- who is still here, and the players' own names find their places
		local taken = {}
		for _, h in ipairs(humans) do
			if h.who and h.who ~= "AI" and h.who ~= "H" and not guestOf(h.who) then h.who = nil end
			if h.who then taken[h.who] = true end
		end
		for _, h in ipairs(humans) do
			if not h.who then
				if not taken["H"] and string.lower(h.name) == string.lower(getPlayerName()) then h.who = "H"; taken["H"] = true end
				for _, g in ipairs(guests) do
					if not h.who and not taken["G" .. g.id] and string.lower(g.name) == string.lower(h.name) then
						h.who = "G" .. g.id; taken[h.who] = true
					end
				end
			end
		end
		if not taken["H"] and humans[1] and not humans[1].who then humans[1].who = "H"; taken["H"] = true end

		-- the saved players and who takes them
		panel(X(20), Y(92), L(930), L(600))
		drawText(FONT_LIST, X(28), Y(98), tr("fe.saved-player-played-by", "#  Saved player  ->  played by"), WHITE, S)
		local rows = {}
		for i, h in ipairs(humans) do
			local by, c
			if h.who == "H" then by, c = tr("fe.name-host-2", "{name} (host)", { name = getPlayerName() }), 0xFF80FF80
			elseif guestOf(h.who) then by, c = guestOf(h.who).name, 0xFF80FF80
			else by, c = tr("fe.ai-general", "AI General"), YELLOW end
			rows[i] = { i .. "  " .. h.name .. "  ->  " .. by, c }
		end
		listBox(mpLoad.list, rows, X(22), Y(116), L(926), L(574), FE_Help.idsFor(nil, "players"))
		local sel = humans[mpLoad.list.selected]
		local function give(who)
			for _, h in ipairs(humans) do if h.who == who then h.who = "AI" end end
			sel.who = who
		end
		if button(tr("fe.me", "Me"), X(28), Y(700), L(200), L(28), sel ~= nil) then give("H") end
		if button(tr("fe.ai-general", "AI General"), X(240), Y(700), L(200), L(28), sel ~= nil) then sel.who = "AI" end

		-- the guests: a click gives the selected player to one
		panel(X(960), Y(92), L(942), L(300))
		drawText(FONT_LIST, X(968), Y(98), T("FRONT_END_CHAT_PLAYER"), WHITE, S)
		local grows = {}
		for i, g in ipairs(guests) do
			local at = nil
			for hi, h in ipairs(humans) do if h.who == "G" .. g.id then at = hi end end
			grows[i] = { g.name .. (at and ("  (" .. at .. ")") or ""), at and 0xFF80FF80 or YELLOW }
		end
		mpLoad.guestList.selected = 0
		listBox(mpLoad.guestList, grows, X(962), Y(116), L(938), L(274), FE_Help.idsFor(nil, "guests"))
		if mpLoad.guestList.selected > 0 and sel then give("G" .. guests[mpLoad.guestList.selected].id) end
		if #guests == 0 then drawText(FONT_LIST, X(970), Y(120), tr("fe.waiting-for-players-to-join", "Waiting for players to join ..."), GREY, S) end
		chatPanel(X(960), Y(400), L(942), L(600))

		-- the guests see this lobby
		local lines = { stripExtension(mpLoad.save or "") }
		for i, h in ipairs(humans) do
			local kind, name = "A", h.name .. " (AI General)"
			if h.who == "H" then kind, name = "H", h.name .. " - " .. getPlayerName()
			elseif guestOf(h.who) then kind, name = "G", h.name .. " - " .. guestOf(h.who).name end
			lines[#lines + 1] = kind .. "|" .. string.gsub(name, "[|\n]", " ") .. "|" .. (h.colour or 0) .. "|0"
		end
		local text = table.concat(lines, "\n")
		if text ~= lastSavedLobbyText then lastSavedLobbyText = text; request("lobby_state", text) end

		-- the host plays one of them, and every guest has one
		local canStart = taken["H"] == true
		for _, g in ipairs(guests) do if not taken["G" .. g.id] then canStart = false end end
		local auto = mpLoad.autoStart and canStart and ((#guests > 0 and getTime() - mpLoad.autoStart > 4) or getTime() - mpLoad.autoStart > 20)
		offerRow(X(28), Y(1033))
		if button(T("FRONT_END_CHAT_START"), X(770), Y(1032), L(182), L(24), canStart) or auto then
			mpLoad.autoStart = nil
			local parts = {}
			for _, h in ipairs(humans) do parts[#parts + 1] = h.id .. "=" .. (h.who or "AI") end
			request("mp_saved_players", table.concat(parts, "|"))
			request("start_multiplayer", mpLoad.save)
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(970), Y(1032), L(182), L(24)) then Screens.mpload.onEscape() end
	end,
	onEscape = function() request("stop_hosting"); pop() end,
}

local mpName, mpAddress, mpPassword = { text = "" }, { text = "" }, { text = "", masked = true }
-- the spectators' own password (a field of mpPassword's: the main chunk has no local to spare)
mpPassword.spectators = { text = "", masked = true }
local mpState = { tab = 1, saves = { selected = 0, scroll = 0 } }

-- The games to join: one list, the local network's first, then each matchmaking service's under
-- its name (getGameList). The rows are the groups' headings and their games; a game row keeps
-- its service and id, so the selection stays on it while the list changes.
local gameList = { scroll = 0, selectedKey = nil, lastRefresh = -100, hideFull = false, hidePassword = false }
local GAME_COLUMNS = { FE_Texts{ trk("games.game", "Game"), 12 }, FE_Texts{ trk("games.map", "Map"), 460 }, FE_Texts{ trk("games.players", "Players"), 860 }, FE_Texts{ trk("games.lock", "Lock"), 1010 }, FE_Texts{ trk("games.mods", "Mods"), 1110 }, FE_Texts{ trk("games.ping", "Ping"), 1330 }, { "", 1440 } }
local function gameRows()
	local rows = {}
	for _, g in ipairs(getGameList()) do
		local heading = g.title
		if g.state ~= "ready" then heading = heading .. "  (" .. g.stateLabel .. (g.text ~= "" and (": " .. g.text) or "") .. ")"
		elseif #g.games == 0 then heading = heading .. "  (" .. tr("fe.no-games-found", "no games found") .. ")" end
		rows[#rows + 1] = { heading = heading, ready = g.state == "ready" }
		for _, game in ipairs(g.games) do
			rows[#rows + 1] = { game = game, service = g.id, key = g.id .. "\t" .. game.id }
		end
	end
	return rows
end

local function drawGameList(x, y, w, h)
	-- every 5 s the services look again
	if getTime() - gameList.lastRefresh > 5 then
		gameList.lastRefresh = getTime()
		refreshGameList()
	end
	panel(x, y, w, h, true)
	for _, c in ipairs(GAME_COLUMNS) do drawText(FONT_LIST, x + L(c[2]), y + L(6), c[1], WHITE, S) end
	local rows = gameRows()
	local rowH = L(20)
	local top = y + L(28)
	local visible = math.floor((h - L(32)) / rowH)
	if hovered(x, y, w, h) and mouse.wheel ~= 0 then gameList.scroll = gameList.scroll - mouse.wheel * 3 end
	gameList.scroll = math.max(0, math.min(gameList.scroll, math.max(0, #rows - visible)))
	local selected, activated = nil, false
	pushClip(x, y, w, h)
	for r = 1, visible do
		local row = rows[gameList.scroll + r]
		if not row then break end
		local ry = top + (r - 1) * rowH
		if row.heading then
			drawText(FONT_BUTTON, x + L(8), ry, row.heading, row.ready and 0xFF80D8FF or GREY, S * 0.8)
		else
			local game = row.game
			local joinable = game.versionOk and game.modsOk
			if row.key == gameList.selectedKey then
				drawImage(ART.listSelection, x + L(2), ry, w - L(4), rowH)
			elseif hovered(x, ry, w, rowH) then
				drawImage(ART.listRollover, x + L(2), ry, w - L(4), rowH)
			end
			if hovered(x, ry, w, rowH) and mouse.pressed then
				if gameList.selectedKey == row.key and gameList.lastClick and getTime() - gameList.lastClick < 0.4 then activated = true end
				gameList.selectedKey = row.key
				gameList.lastClick = getTime()
			end
			local c = joinable and YELLOW or GREY
			local players = game.players .. " / " .. game.places
			if game.allowSpectators then players = players .. "  " .. (game.relay ~= "" and tr("fe.count-watch-relay", "+{count} watch (relay)", { count = game.spectators }) or tr("fe.count-watch", "+{count} watch", { count = game.spectators })) end
			local cells = {
				game.name, FE_Help.mapName(game.map), players, game.password and tr("games.locked", "locked") or "",
				game.versionOk and game.mods or tr("fe.other-version", "other version"),
				game.ping >= 0 and tr("fe.ping-ms", "{ping} ms", { ping = game.ping }) or "-",
				game.running and tr("games.in-progress", "in progress") or tr("games.lobby", "lobby"),
			}
			for i, text in ipairs(cells) do
				local colour = c
				if i == 5 and game.versionOk then colour = game.modsOk and 0xFF80FF80 or 0xFF6060FF end
				drawText(FONT_LIST, x + L(GAME_COLUMNS[i][2]), ry + L(2), text, colour, S)
			end
			if row.key == gameList.selectedKey then selected = row end
		end
	end
	popClip()
	return selected, activated
end

-- test runs: "menuTest": { "open": ["multiplayer.games"] } shows the list
local function openGamesTab() mpState.tab = 3 end
Screens.multiplayer = {
	background = sunsetBackground,
	open = function()
		mpName.text = getPlayerName()
		mpAddress.text = getJoinAddress()
		focusedField = mpName
	end,
	draw = function()
		title(T("FRONT_END_MAIN_MENU_MULTIPLAYER"))
		-- a new game on a map, or a saved game to go on with
		-- or a game to join: the local network's and the matchmaking services'
		mpState.tab = tabs({ tr("fe.new-game", "New Game"), T("FRONT_END_MAIN_MENU_LOAD_GAME"), tr("fe.find-games", "Find Games") }, mpState.tab, X(20), Y(50), L(30), nil,
			{ FE_Help.idsFor(nil, "new-game"), FE_Help.idsFor(nil, "load-game"), FE_Help.idsFor(nil, "games") })
		local chosen, listed, activated
		if mpState.tab == 1 then
			chosen = levelPicker(X(20), Y(80), L(1880), L(880))
		elseif mpState.tab == 3 then
			listed, activated = drawGameList(X(20), Y(80), L(1880), L(880))
			-- the filter
			local fx = X(1160)
			for _, f in ipairs({ { "hideFull", tr("fe.hide-full", "Hide full") }, { "hidePassword", tr("fe.hide-locked", "Hide locked") } }) do
				if roundButton(fx, Y(52), L(22), gameList[f[1]], true, FE_Help.idsFor(nil, f[1] == "hideFull" and "games/hide-full" or "games/hide-locked"), f[2]) then
					gameList[f[1]] = not gameList[f[1]]
					setGameListFilter({ hideFull = gameList.hideFull, hidePassword = gameList.hidePassword })
				end
				drawText(FONT_LIST, fx + L(28), Y(56), f[2], YELLOW, S)
				fx = fx + math.max(L(140), L(48) + textWidth(FONT_LIST, f[2], S)) -- (longer in other languages)
			end
			if button(tr("fe.refresh", "Refresh"), X(1600), Y(50), L(180), L(26)) then
				gameList.lastRefresh = getTime()
				refreshGameList()
			end
			-- why the selected game can't be joined
			if listed and not listed.game.versionOk then
				drawText(FONT_LIST, X(24), Y(1056), tr("fe.another-version-of-wkbai-hosts-this-game", "Another version of wkbai hosts this game"), 0xFF6060FF, S)
			elseif listed and not listed.game.modsOk then
				drawText(FONT_LIST, X(24), Y(1056), tr("fe.mods-reason", "Mods: {reason}", { reason = listed.game.modsWhy }), 0xFF6060FF, S)
			end
		else
			local saves = savesOfType(".sav")
			local names = {}
			for i, sv in ipairs(saves) do names[i] = stripExtension(sv) end
			panel(X(20), Y(80), L(1880), L(880))
			listBox(mpState.saves, names, X(22), Y(82), L(1876), L(876), FE_Help.idsFor(nil, "load-game"))
			chosen = saves[mpState.saves.selected]
		end
		-- the player name (both), the host's address (joining: "address" or "address:port")
		drawText(FONT_LIST, X(24), Y(972), tr("fe.name", "Name"), WHITE, S)
		textField(mpName, X(80), Y(966), L(360), L(28), "|", 24)
		drawText(FONT_LIST, X(470), Y(972), tr("fe.host-address", "Host address"), WHITE, S)
		local enterJoin = textField(mpAddress, X(580), Y(966), L(420), L(28), " ", 200) -- (a relay's address, game and key)
		-- a game created with a password takes only guests who give it (empty: anyone)
		drawText(FONT_LIST, X(1030), Y(972), tr("fe.password", "Password"), WHITE, S)
		textField(mpPassword, X(1130), Y(966), L(300), L(28), "", 32)
		-- a hosted game's spectators may have a password of their own (empty: the players'); a
		-- guest who gives it may only watch
		drawText(FONT_LIST, X(1030), Y(1012), tr("fe.spectators", "Spectators"), WHITE, S)
		mpPassword.spectators.hint = tr("fe.the-same", "the same")
		textField(mpPassword.spectators, X(1130), Y(1006), L(300), L(28), "", 32)
		local name = string.match(mpName.text, "^%s*(.-)%s*$")
		local function remember()
			request("player_name", name)
			request("join_address", mpAddress.text)
			request("host_password", mpPassword.text)
			request("join_password", mpPassword.text)
			request("spectator_password", mpPassword.spectators.text)
		end
		if button(T("FRONT_END_MULTIPLAYER_BUTTON_CREATE"), X(1468), Y(1052), L(210), L(24), chosen ~= nil and name ~= "" and mpState.tab ~= 3) then
			remember()
			request("host")
			if mpState.tab == 1 then
				push("mphost")
			else
				mpLoad.save = chosen
				push("mpload")
			end
		end
		if (button(T("FRONT_END_MULTIPLAYER_BUTTON_JOIN_IP"), X(1250), Y(1052), L(210), L(24), name ~= "" and mpAddress.text ~= "") or enterJoin)
			and name ~= "" and mpAddress.text ~= "" then
			remember()
			request("join", mpAddress.text)
		end
		-- a game from the list (double click, or the button)
		if mpState.tab == 3 then
			local canJoin = listed ~= nil and name ~= "" and listed.game.versionOk and listed.game.modsOk
			if (button(tr("fe.join-game", "Join game"), X(1032), Y(1052), L(210), L(24), canJoin, nil, FE_Help.idsFor(nil, "join")) or activated) and canJoin then
				remember()
				request("join_listing", listed.key)
			end
			-- a running game whose spectators go to a relay: watched there
			local canWatch = listed ~= nil and name ~= "" and listed.game.relay ~= "" and listed.game.running and listed.game.versionOk
			if button(tr("fe.watch-game", "Watch game"), X(814), Y(1052), L(210), L(24), canWatch, nil, FE_Help.idsFor(nil, "watch-relay")) and canWatch then
				remember()
				request("watch_relay", listed.game.relay .. "\t" .. listed.game.relayGame .. "\t" .. (listed.game.relayKey or ""))
			end
		else
			-- "<relay address>/<game id>[/<host key>]" in the address field: watched through that
			-- relay (the host key's fingerprint, as the host's chat shows it: the game checked
			-- against the host's)
			local relayAddress, relayGame, relayKey = string.match(mpAddress.text, "^%s*([^/%s]+)/([%w_%-]+)/?(%x*)%s*$")
			if button(tr("fe.watch-relay", "Watch (relay)"), X(1032), Y(1052), L(210), L(24), relayAddress ~= nil and name ~= "", nil, FE_Help.idsFor(nil, "watch-relay")) and relayAddress and name ~= "" then
				remember()
				request("watch_relay", relayAddress .. "\t" .. relayGame .. "\t" .. relayKey)
			end
		end
		if button(T("FRONT_END_BUTTON_BACK"), X(1697), Y(1052), L(210), L(24)) then pop() end
	end,
}

-- Options ------------------------------------------------------------------------------
-- wkbre2's own settings, a page per tab (pages and settings come from MenuOptions.cpp), drawn
-- with the original's sliders and buttons.

local optionsState = { page = 1, scroll = 0, texts = {}, lastPage = {} }

local function sliderPosition(o, v)
	if o.logarithmic and o.min > 0 then
		return math.log(v / o.min) / math.log(o.max / o.min)
	end
	return (v - o.min) / (o.max - o.min)
end

local function sliderValue(o, p)
	local v
	if o.logarithmic and o.min > 0 then
		v = o.min * math.exp(p * math.log(o.max / o.min))
	else
		v = o.min + p * (o.max - o.min)
	end
	if o.step and o.step > 0 then v = math.floor(v / o.step + 0.5) * o.step end
	return v
end

local function formatValue(o, v)
	if string.find(o.format, "%%%%") then return string.format(o.format, v * 100) end
	return string.format(o.format, v)
end


-- The Keyboard page (Controls): every key action of the game (interface/KeyBindings.cpp) under
-- its group's heading, two keys each. A key button clicked waits for a key or combination (Esc:
-- left as it was); a key that another action uses where this one works asks whether to swap the
-- two or clear the other's. Default puts an action's own keys back, Reset all every action's.
local RED = 0xFF3030E0
local keyState = { scroll = 0, capture = nil }

-- a key's name as shown: punctuation in words (the bitmap fonts have no brackets, and their thin
-- "-" can vanish when scaled)
local KEY_WORDS = FE_Texts{ ["-"] = trk("keyname.minus", "Minus"), ["+"] = trk("keyname.plus", "Plus"), ["="] = trk("keyname.equals", "Equals"), ["["] = trk("keyname.left-bracket", "Left bracket"), ["]"] = trk("keyname.right-bracket", "Right bracket"),
	[";"] = trk("keyname.semicolon", "Semicolon"), ["'"] = trk("keyname.apostrophe", "Apostrophe"), ["\\"] = trk("keyname.backslash", "Backslash"), ["/"] = trk("keyname.slash", "Slash"), ["`"] = trk("keyname.grave", "Grave"), [","] = trk("keyname.comma", "Comma"), ["."] = trk("keyname.period", "Period"),
	-- SDL's names of the other keys (SDL_GetScancodeName) and the modifiers (KeyChord::text)
	["Up"] = trk("keyname.up", "Up"), ["Down"] = trk("keyname.down", "Down"), ["Left"] = trk("keyname.left", "Left"), ["Right"] = trk("keyname.right", "Right"), ["Space"] = trk("keyname.space", "Space"),
	["Return"] = trk("keyname.return", "Return"), ["Escape"] = trk("keyname.escape", "Escape"), ["Tab"] = trk("keyname.tab", "Tab"), ["Backspace"] = trk("keyname.backspace", "Backspace"), ["Delete"] = trk("keyname.delete", "Delete"),
	["Insert"] = trk("keyname.insert", "Insert"), ["Home"] = trk("keyname.home", "Home"), ["End"] = trk("keyname.end", "End"), ["PageUp"] = trk("keyname.page-up", "Page Up"), ["PageDown"] = trk("keyname.page-down", "Page Down"),
	["CapsLock"] = trk("keyname.caps-lock", "Caps Lock"), ["PrintScreen"] = trk("keyname.print-screen", "Print Screen"), ["ScrollLock"] = trk("keyname.scroll-lock", "Scroll Lock"), ["Pause"] = trk("keyname.pause", "Pause"), ["Numlock"] = trk("keyname.num-lock", "Num Lock"),
	["Ctrl"] = trk("keyname.ctrl", "Ctrl"), ["Shift"] = trk("keyname.shift", "Shift"), ["Alt"] = trk("keyname.alt", "Alt"), ["Left Ctrl"] = trk("keyname.left-ctrl", "Left Ctrl"), ["Right Ctrl"] = trk("keyname.right-ctrl", "Right Ctrl"),
	["Left Shift"] = trk("keyname.left-shift", "Left Shift"), ["Right Shift"] = trk("keyname.right-shift", "Right Shift"), ["Left Alt"] = trk("keyname.left-alt", "Left Alt"), ["Right Alt"] = trk("keyname.right-alt", "Right Alt"), ["Keypad Enter"] = trk("keyname.keypad-enter", "Keypad Enter") }
local function keyLabel(key)
	-- the modifiers up to the last "+" that isn't the key itself
	local cut = 0
	for i = 1, #key - 1 do if string.sub(key, i, i) == "+" then cut = i end end
	local mods, name = string.sub(key, 1, cut), string.sub(key, cut + 1)
	mods = string.gsub(mods, "%a+", function(m) return KEY_WORDS[m] end)
	local pad = string.match(name, "^Keypad (.)$")
	if pad then return mods .. tr("fe.keypad-key", "Keypad {key}", { key = KEY_WORDS[pad] or pad }) end
	return mods .. (KEY_WORDS[name] or name)
end

local function applyKeyBinding(id, slot, key)
	local conflicts = getKeyConflicts(id, slot, key)
	if #conflicts == 0 then
		setKeyBinding(id, slot, key)
		return
	end
	local old = getKeyBinding(id, slot)
	local names = {}
	for _, c in ipairs(conflicts) do names[#names + 1] = c.name end
	dialog = { text = tr("fe.key-is-already-used-for-names", "{key} is already used for: {names}.", { key = keyLabel(key), names = table.concat(names, ", ") }), buttons = {
		-- the other action gets this one's old key (none if it had none)
		{ tr("fe.swap", "Swap"), function()
			dialog = nil
			for _, c in ipairs(conflicts) do setKeyBinding(c.id, c.slot, "") end
			setKeyBinding(conflicts[1].id, conflicts[1].slot, old)
			setKeyBinding(id, slot, key)
		end },
		{ tr("fe.clear-the-other", "Clear the other"), function()
			dialog = nil
			for _, c in ipairs(conflicts) do setKeyBinding(c.id, c.slot, "") end
			setKeyBinding(id, slot, key)
		end },
		{ T("FRONT_END_BUTTON_CANCEL"), function() dialog = nil end },
	} }
end

local function startKeyCapture(id, slot)
	keyState.capture = { id = id, slot = slot }
	beginKeyCapture()
end

local function keyboardPage(px, py, pw, ph)
	-- the key being waited for (before Options' own Esc: Esc here only stops the waiting)
	if keyState.capture and not dialog then
		local state, key = pollKeyCapture()
		if state == "done" then
			local c = keyState.capture
			keyState.capture = nil
			applyKeyBinding(c.id, c.slot, key)
		elseif state == "cancelled" then
			keyState.capture = nil
		end
	end
	-- the rows: a heading for each group, then its actions
	local rowsList, lastGroup = {}, nil
	for _, a in ipairs(getKeyActions()) do
		if a.group ~= lastGroup then
			rowsList[#rowsList + 1] = { heading = a.group }
			lastGroup = a.group
		end
		rowsList[#rowsList + 1] = a
	end
	local rowH = L(42)
	local top, bottom = py + L(16), py + ph - L(64)
	local rows = math.floor((bottom - top) / rowH)
	if hovered(px, py, pw, ph) and mouse.wheel ~= 0 then keyState.scroll = keyState.scroll - mouse.wheel * 3 end
	keyState.scroll = math.max(0, math.min(keyState.scroll, math.max(0, #rowsList - rows)))
	local nameX, k1X, k2X, defX = px + L(60), X(1000), X(1270), X(1560)
	local kw, kh = L(250), L(32)
	pushClip(px, py, pw, ph)
	for r = 1, rows do
		local row = rowsList[keyState.scroll + r]
		if not row then break end
		local ry = top + (r - 1) * rowH
		if row.heading then
			drawText(FONT_BUTTON, px + L(30), ry + L(8), row.heading, YELLOW, S)
			if r == 1 then
				drawText(FONT_LIST, k1X + L(8), ry + L(16), tr("fe.key", "Key"), GREY, S)
				drawText(FONT_LIST, k2X + L(8), ry + L(16), tr("fe.second-key", "Second key"), GREY, S)
			end
		else
			drawText(FONT_TEXT, nameX, ry + (rowH - fontHeight(FONT_TEXT, S)) / 2 - L(2), row.name, row.cheat and 0xFFB4B4B4 or WHITE, S)
			for slot = 1, 2 do
				local bx = slot == 1 and k1X or k2X
				local by = ry + (rowH - kh) / 2
				local waiting = keyState.capture and keyState.capture.id == row.id and keyState.capture.slot == slot
				local key = getKeyBinding(row.id, slot)
				local label = waiting and tr("fe.press-a-key", "Press a key...") or (key ~= "" and keyLabel(key) or tr("fe.none", "(none)"))
				uiElement("key:" .. row.id .. ":" .. slot, label, bx, by, kw, kh, true) -- (agent control: the cell by its action)
				if button(label, bx, by, kw, kh, true, waiting, "key/" .. row.id) then startKeyCapture(row.id, slot) end
				-- a key that another action uses where this one works
				if key ~= "" and #getKeyConflicts(row.id, slot, key) > 0 then
					drawFrame(bx - L(3), by - L(3), kw + L(6), kh + L(6), RED, L(2))
				end
			end
			if keyState.capture and keyState.capture.id == row.id then
				-- (no key at all in the slot waited for)
				if button(tr("fe.clear", "Clear"), defX, ry + (rowH - kh) / 2, L(150), kh, nil, nil, "key/" .. row.id) then
					setKeyBinding(row.id, keyState.capture.slot, "")
					keyState.capture = nil
				end
			elseif button(tr("fe.default", "Default"), defX, ry + (rowH - kh) / 2, L(150), kh, not isKeyBindingDefault(row.id), nil, "key/" .. row.id) then
				resetKeyBinding(row.id)
			end
		end
	end
	popClip()
	local hint = keyState.capture and tr("fe.press-the-key-or-combination-with-ctrl", "Press the key or combination (with Ctrl, Shift or Alt held). Esc: leave it as it was.")
		or tr("fe.click-a-key-to-change-it-a-red-frame", "Click a key to change it. A red frame: another action uses that key too.")
	drawText(FONT_LIST, px + L(30), py + ph - L(44), hint, GREY, S)
	if #rowsList > rows then
		drawText(FONT_LIST, px + L(30), py + ph - L(24), tr("fe.scroll-for-more-keys", "Scroll for more keys"), GREY, S)
	end
	if button(tr("fe.reset-all-to-defaults", "Reset all to defaults"), px + pw - L(330), py + ph - L(52), L(300), L(30), nil, nil, "ui/frontend/options/keyboard/reset-all") then
		confirm(tr("fe.put-every-key-back-to-its-default", "Put every key back to its default?"), function() resetAllKeyBindings(); keyState.capture = nil end)
	end
end

-- The Quality page (Graphics): the tiers of MenuOptions.cpp's "graphicsPreset" (GraphicsPresets.h)
-- as a row of buttons, what the chosen one does, the graphics card, and the graphics benchmark
-- (PlayerBenchmark.h; from the main menu only: it starts a scene of its own). A global table: the
-- file has no room for more top-level locals.
FE_Quality = {
	NAMES = FE_Texts{ trk("preset.original", "Original"), trk("preset.low", "Low"), trk("preset.medium", "Medium"), trk("preset.high", "High"), trk("preset.very-high", "Very high"), trk("preset.ultra", "Ultra") },
	TEXT = FE_Texts{
		trk("preset.about.the-original-games-look-its-water-fire-and", "The original game's look: its water, fire and cloud shadows, models lit as in the original, no grass, no effects after the picture."),
		trk("preset.about.light-the-new-water-at-low-the-new-fire", "Light: the new water at Low, the new fire, clouds' shadows moving with the wind, models lit point by point with the sky's light, FXAA."),
		trk("preset.about.volumetric-clouds-low-medium-water-short", "Volumetric clouds (Low), Medium water, short grass, ambient occlusion and bloom, TAA, the terrain smoothed a little."),
		trk("preset.about.high-water-medium-clouds-full-grass-bounced", "High water, Medium clouds, full grass, bounced light (Low), reflections on buildings, finer building shadows, the High fire, AMD FSR 3.1 anti-aliasing, a longer view, Extend map: Near."),
		trk("preset.about.very-high-water-high-clouds-bounced-light", "Very high water, High clouds, bounced light (High), the ground's relief (parallax), the finest building shadows, a view far over the map's edge, Extend map: Far with its trees."),
		trk("preset.about.ultra-water-ultra-clouds-with-high-detail", "Nearly everything at its highest: water, clouds and bounced light at Ultra, ray-traced shadows and reflections, and the land to the horizon, with only the weather's haze."),
	},
	draw = function(px, py, pw, ph)
		local current = math.floor(getOption("graphicsPreset") + 0.5)
		local x, y = px + L(60), py + L(30)
		FE_Help.context = "option/graphicsPreset"
		drawText(FONT_BUTTON, x, y, tr("fe.graphics-quality", "Graphics quality"), WHITE, S)
		local bw, bh, gap = L(250), L(40), L(16)
		local by = y + L(44)
		for t = 0, 5 do
			local label = FE_Quality.NAMES[t + 1]
			if button(label, x + t * (bw + gap), by, bw, bh, true, current == t, "option/graphicsPreset") then
				setOption("graphicsPreset", t)
			end
		end
		local ty = by + bh + L(26)
		if current >= 0 and current <= 5 then
			for _, line in ipairs(wrapText(FONT_TEXT, FE_Quality.TEXT[current + 1], pw - L(120))) do
				drawText(FONT_TEXT, x, ty, line, YELLOW, S)
				ty = ty + L(28)
			end
			-- (the player's own view and look leave the quality as it is: PresetOwn)
			local own = getGraphicsInfo()
			local text = own.ownView and own.ownLook and tr("fe.with-your-own-view-distance-and-fog-and-look", "With your own view distance and fog, HDR look and ground sheen. Choose the quality again to set those too.")
				or own.ownView and tr("fe.with-your-own-view-distance-and-fog", "With your own view distance and fog. Choose the quality again to set those too.")
				or own.ownLook and tr("fe.with-your-own-hdr-look-and-ground-sheen", "With your own HDR look and ground sheen. Choose the quality again to set those too.")
			for _, line in ipairs(text and wrapText(FONT_TEXT, text, pw - L(120)) or {}) do
				drawText(FONT_TEXT, x, ty, line, WHITE, S)
				ty = ty + L(28)
			end
			-- (saved Ultra settings moved to the new Ultra by an update: told once, while the
			-- Options stay open)
			if takePresetNote() then
				FE_Quality.ultraNote = true
			end
			if FE_Quality.ultraNote and current == 5 then
				for _, line in ipairs(wrapText(FONT_TEXT, tr("fe.ultra-shows-more-now", "New in this version: Ultra shows more than before and needs a faster graphics card. If it runs too slowly, Very high is the lighter choice."), pw - L(120))) do
					drawText(FONT_TEXT, x, ty, line, WHITE, S)
					ty = ty + L(28)
				end
			end
		else
			drawText(FONT_TEXT, x, ty, tr("fe.custom-your-own-choice-of-settings-on-the", "Custom: your own choice of settings on the other graphics pages."), YELLOW, S)
			ty = ty + L(28)
		end
		ty = ty + L(14)
		local info = getGraphicsInfo()
		local notes = {
			tr("fe.a-quality-sets-the-settings-of-the-other", "A quality sets the settings of the other graphics pages, the view distance and fog too; change a quality setting afterwards and it shows Custom. The picture's sliders, V-sync and the upscaling stay as you set them."),
			tr("fe.building-shadow-detail-and-texture", "Building shadow detail and texture filtering take effect from the next map. Extend map is built when you press OK."),
		}
		if info.known then
			notes[#notes + 1] = (info.rayTracing and tr("fe.your-graphics-card-name-memory-mb-ray", "Your graphics card: {name}, {memory} MB, ray tracing yes. Suggested for it: {preset} ({rule}).", { name = info.name, memory = info.vramMB, preset = info.suggested, rule = info.rule })
				or tr("fe.your-graphics-card-name-memory-mb-ray-2", "Your graphics card: {name}, {memory} MB, ray tracing no (Ultra keeps Very high's shadows and reflections). Suggested for it: {preset} ({rule}).", { name = info.name, memory = info.vramMB, preset = info.suggested, rule = info.rule }))
		end
		for _, note in ipairs(notes) do
			for _, line in ipairs(wrapText(FONT_LIST, note, pw - L(120))) do
				drawText(FONT_LIST, x, ty, line, GREY, S)
				ty = ty + L(22)
			end
			ty = ty + L(8)
		end
		FE_Help.context = "ui/frontend/options/preset/benchmark"
		ty = ty + L(20)
		local inMenu = getPlace() == "menu"
		if button(tr("fe.benchmark", "Benchmark"), x, ty, L(300), bh, inMenu and not dialog, nil, "ui/frontend/options/preset/benchmark") then
			confirm(tr("fe.run-the-graphics-benchmark-it-plays-a-short", "Run the graphics benchmark? It plays a short scene for up to a minute, then suggests a quality. Changes on this screen that you have not saved with OK are undone."), function()
				revertOptions()
				pop()
				request("graphics_benchmark")
			end)
		end
		local text = inMenu and tr("fe.tries-the-qualities-in-turn-on-a-short", "Tries the qualities in turn on a short scene and suggests the highest that keeps 60 frames a second at this resolution. You accept it or keep your settings.")
			or tr("fe.the-benchmark-starts-from-the-main-menus", "The benchmark starts from the main menu's Options.")
		for i, line in ipairs(wrapText(FONT_LIST, text, pw - L(480))) do
			drawText(FONT_LIST, x + L(330), ty + (i - 1) * L(22), line, GREY, S)
		end
		FE_Help.context = nil
	end,
}

Screens.options = {
	background = sunsetBackground,
	open = function() beginEditOptions(); FE_Quality.ultraNote = nil; optionsState.scroll = 0; optionsState.texts = {}; keyState.capture = nil end,
	draw = function()
		title(T("FRONT_END_OPTIONS_TITLE"))
		-- the pages' groups as tabs (a page without one: a tab of its own), the group's pages as a
		-- second row of tabs under it
		local pages = getOptionPages()
		local groups, groupOf = {}, {}
		for i, p in ipairs(pages) do
			local g = (p.group ~= nil and p.group ~= "") and p.group or p.title
			if not groupOf[g] then
				groups[#groups + 1] = { title = g, pages = {} }
				groupOf[g] = #groups
			end
			table.insert(groups[groupOf[g]].pages, i)
		end
		local before = optionsState.page
		local current = pages[optionsState.page] or pages[1]
		local gi = groupOf[(current.group ~= nil and current.group ~= "") and current.group or current.title]
		local glabels, ghelps = {}, {}
		for i, g in ipairs(groups) do
			glabels[i] = g.title
			ghelps[i] = #g.pages == 1 and ("ui/frontend/options/" .. pages[g.pages[1]].id) or ("ui/frontend/options/" .. FE_Help.slug(g.title))
		end
		local ng = tabs(glabels, gi, X(90), Y(70), L(30), nil, ghelps)
		if ng ~= gi then
			optionsState.page = optionsState.lastPage[ng] or groups[ng].pages[1]
			gi = ng
		end
		local top = Y(100)
		local group = groups[gi]
		if #group.pages > 1 then
			local slabels, shelps, si = {}, {}, 1
			for k, idx in ipairs(group.pages) do
				slabels[k] = pages[idx].title
				shelps[k] = "ui/frontend/options/" .. pages[idx].id
				if idx == optionsState.page then si = k end
			end
			optionsState.page = group.pages[tabs(slabels, si, X(90), Y(104), L(28), nil, shelps)]
			top = Y(136)
		end
		optionsState.lastPage[gi] = optionsState.page
		if optionsState.page ~= before then optionsState.scroll = 0; keyState.capture = nil end
		local px, py, pw, ph = X(90), top, L(1740), L(900) - (top - Y(100))
		panel(px, py, pw, ph, true)

		local page = pages[optionsState.page]
		if page and page.id == "keyboard" then
			keyboardPage(px, py, pw, ph)
		elseif page and page.id == "preset" then
			FE_Quality.draw(px, py, pw, ph)
		else
		local options = page and getOptions(page.id) or {}
		local rowH = L(64)
		local rows = math.floor((ph - L(20)) / rowH)
		if hovered(px, py, pw, ph) and mouse.wheel ~= 0 then optionsState.scroll = optionsState.scroll - mouse.wheel end
		optionsState.scroll = math.max(0, math.min(optionsState.scroll, math.max(0, #options - rows)))
		local restart = false
		local tip
		for r = 1, rows do
			local o = options[optionsState.scroll + r]
			if not o then break end
			local enabled = isOptionEnabled(o.id)
			-- (Fog start does nothing where the weather haze makes the fog: in a game with day and
			-- night or seasons. The main menu doesn't know the next game, so there it only says so)
			local note
			if o.id == "fogStart" and enabled and getOption("airFog") ~= 0 then
				if gameHasAir() then
					enabled = false
					note = tr("fe.fog-start-set-by-haze", "In this game the weather haze sets it")
				elseif getPlace() == "menu" then
					note = tr("fe.fog-start-not-with-haze", "Has no effect in games with day and night or seasons: there the weather haze sets it")
				end
			end
			local ry = py + L(20) + (r - 1) * rowH
			-- the help: the whole row, and every control in it, is this setting's
			FE_Help.context = "option/" .. o.id
			helpZone(FE_Help.context, px, ry, pw, rowH)
			if o.tip ~= "" and hovered(px, ry, pw - L(40), rowH) then tip = o.tip end
			local labelColour = enabled and WHITE or GREY
			-- the label right-aligned before the centre, the control after it
			local lw = textWidth(FONT_BUTTON, o.label, S)
			drawText(FONT_BUTTON, X(900) - lw, ry + (rowH - fontHeight(FONT_BUTTON, S)) / 2 - L(6), o.label, labelColour, S)
			local cx = X(940)
			local v = getOption(o.id)
			if o.type == "toggle" then
				local text = (v ~= 0) and T("FRONT_END_BUTTON_ON") or T("FRONT_END_BUTTON_OFF")
				if button(text, cx, ry + L(6), L(172), L(38), enabled) then setOption(o.id, (v ~= 0) and 0 or 1) end
				-- its own slider to the right (the ambience's volumes), with its help
				local b = o.beside
				if b then
					local benabled = isOptionEnabled(b.id)
					local bx = cx + L(200)
					helpZone("option/" .. b.id, bx - L(6), ry, L(320), rowH)
					local p = sliderPosition(b, getOption(b.id))
					local np = slider(b.id, p, bx - L(6), ry - L(4), L(210), benabled)
					if np ~= p then setOption(b.id, sliderValue(b, np)) end
					drawText(FONT_LIST, bx + L(220), ry + L(22), formatValue(b, getOption(b.id)), benabled and YELLOW or GREY, S)
				end
			elseif o.type == "text" then
				-- an entry line, written into the setting as it is typed; the hint while empty
				local state = optionsState.texts[o.id]
				if not state then
					-- (a key or a password shows as stars)
					state = { text = getOptionText(o.id), masked = o.secret }
					optionsState.texts[o.id] = state
				end
				local fx, fy, fw, fh = cx, ry + L(8), L(700), L(34)
				if enabled then
					textField(state, fx, fy, fw, fh, o.id ~= "nakamaTitle" and " " or nil, o.maxLength)
					if state.text ~= getOptionText(o.id) then setOptionText(o.id, state.text) end
				else
					panel(fx, fy, fw, fh)
				end
				local ty = fy + (fh - fontHeight(FONT_TEXT, S)) / 2
				if state.text == "" then
					drawText(FONT_TEXT, fx + L(14), ty, o.hint, GREY, S)
				elseif not enabled then
					drawText(FONT_TEXT, fx + L(8), ty, o.secret and string.gsub(state.text, "[%z\1-\127\194-\244][\128-\191]*", "*") or state.text, GREY, S)
				end
			elseif o.type == "button" then
				-- an action (Reset picture): runs once a click
				if button(tr("fe.reset", "Reset"), cx, ry + L(6), L(172), L(38), enabled) then setOption(o.id, 1) end
			elseif o.type == "choice" then
				local index = math.floor(v + 0.5)
				local text = o.choices[index + 1] or "?"
				if button(text, cx, ry + L(6), L(220), L(38), enabled) then setOption(o.id, (index + 1) % #o.choices) end
				-- (no person has checked these texts yet)
				local _, _, machine, complete = getLanguage()
				if o.id == "language" and not complete then
					drawText(FONT_LIST, cx + L(240), ry + L(4), tr("language.not-complete", "Not complete: parts are in English"), GREY, S)
				end
				if o.id == "language" and machine > 0 then
					drawText(FONT_LIST, cx + L(240), ry + L(22), tr("option.language.machine", "Translated by a machine. You can help: redata/lang/TRANSLATING.md"), GREY, S)
				end
			else
				local p = sliderPosition(o, v)
				local np = slider(o.id, p, cx - L(6), ry - L(4), L(210), enabled)
				if np ~= p then setOption(o.id, sliderValue(o, np)) end
				drawText(FONT_LIST, cx + L(220), ry + L(22), formatValue(o, getOption(o.id)), enabled and YELLOW or GREY, S)
				-- a swatch of the fog colour after its last channel (colours are 0xAABBGGRR)
				if o.id == "fogColourB" and enabled then
					local function channel(id) return math.floor(math.max(0, math.min(1, getOption(id))) * 255 + 0.5) end
					local colour = 0xFF000000 + channel("fogColourB") * 0x10000 + channel("fogColourG") * 0x100 + channel("fogColourR")
					drawRect(cx + L(300), ry + L(8), L(60), L(36), PANEL_BORDER)
					drawRect(cx + L(302), ry + L(10), L(56), L(32), colour)
				end
			end
			if note then
				for k, line in ipairs(wrapText(FONT_LIST, note, px + pw - L(40) - (cx + L(300)))) do
					drawText(FONT_LIST, cx + L(300), ry + L(4) + (k - 1) * L(18), line, GREY, S)
				end
			end
			if o.needsRestart then
				drawText(FONT_LIST, cx + L(240), ry + L(22), tr("fe.after-a-restart", "(after a restart)"), GREY, S)
				restart = true
			end
		end
		FE_Help.context = nil
		if #options > rows then
			-- a scrollbar along the panel's right edge: the thumb as long as the share of the
			-- settings in view; dragged, or a click on the track jumps there
			optionsState.scroll = FE_ScrollBar("options/scrollbar", optionsState.scroll, rows, #options,
				px + pw - L(34), py + L(20), L(16), rows * rowH - L(8))
		end
		-- the graphics pages: Default puts the page's settings back (Cancel still undoes it)
		if page and page.groupId == "Graphics" and page.id ~= "preset" and not dialog
			and button(tr("fe.default", "Default"), X(90), Y(1022), L(210), L(26)) then
			resetOptionsPage(page.id)
			optionsState.texts = {}
		end
		if tip and not dialog then FE_Help.drawTip(tip) end
		end
		if dialog then
			-- (Esc closes the question, not the Options screen)
			if isKeyPressed("Escape") then dialog = nil end
		elseif button(T("FRONT_END_BUTTON_OK"), X(735), Y(1022), L(210), L(26)) then
			saveOptions()
			pop()
		elseif button(T("FRONT_END_BUTTON_CANCEL"), X(975), Y(1022), L(210), L(26)) or isKeyPressed("Escape") then
			revertOptions()
			pop()
		end
	end,
}

-- In-game menu (Esc) -------------------------------------------------------------------

InGameMenuItems = {
	{ key = "IN_GAME_Return_To_Game", action = function() pop() end },
	-- single player and the multiplayer host; "Save Game" asks for a name the first time
	{ key = "IN_GAME_Save", enabled = function() return canSaveGame() end, action = function()
		if getCurrentSave() ~= "" then request("save", getCurrentSave()) else push("save") end
	end },
	{ key = "IN_GAME_Save_As", enabled = function() return canSaveGame() end, action = function() push("save") end },
	{ key = "IN_GAME_Load", action = function() push("load") end },
	{ key = "IN_GAME_Restart_Level", action = function()
		confirm(T("RESTART_LEVEL_ARE_YOU_SURE"), function() request("restart") end)
	end },
	{ key = "IN_GAME_Options", action = function() push("options") end },
	{ key = "IN_GAME_Exit_To_Main_Menu", action = function()
		confirm(T("IN_GAME_Exit_To_Main_Menu") .. "?", function() request("exit_to_menu") end)
	end },
	{ key = "IN_GAME_Exit_Application", action = function()
		confirm(T("IN_GAME_Exit_Application") .. "?", function() request("quit") end)
	end },
}

Screens.ingame = {
	draw = function()
		drawRect(0, 0, W, H, DIM)
		local n = #InGameMenuItems
		local h = L(74.25) * (n - 1) + L(38) + L(150)
		local w = L(330)
		local x, y = X(960) - w / 2, (H - h) / 2
		goldFrame(x, y, w, h)
		if isSinglePlayer() then
			centredText(FONT_BUTTON, T("INGAME_GAME_PAUSED"), x, y + L(42), w, L(30), 0xFF9CE6F0)
		end
		buttonColumn(InGameMenuItems, y + L(90), y + h - L(60))
	end,
}

---------------------------------------------------------------------------- Game windows
-- In game, under the in-game menu: the level scripts' text windows (GAME_TEXT_WINDOW: the
-- campaign briefings, the tutorials' steps, quest texts) and the mission objectives. WKB.exe's
-- CGameTextWindow and Mission_Objectives_Window are both its framed in-game dialog (the gold
-- frame of Interface\InGame\Menus\Backgrounds, base class 0x76b5c0); the text window writes in
-- the font "Text Box - 15" (0x77e490).

local FONT_GAME_TEXT = "Text_Box 15"
local GAME_TEXT_COLOUR = 0xFFFFFFFF
-- The windows draw at a whole-number scale of the original's pixels (1 up to a window 1.7
-- times 1080 high, then 2, ...): the bitmap fonts stay sharp instead of being resampled at
-- 0.71 or 1.33. Inside them S (and so L) is that scale.
local function gameWindowScale(s) return math.max(1, math.floor(s + 0.3)) end
-- The frame: the in-game dialog's pieces (50 x 50) carry a soft black drop shadow outside the
-- gold rim, 24 of their pixels; over the bright landscape that reads as a black border, so the
-- game windows leave it out (a few pixels of it stay, as an edge)
local FRAME_CROP = 24
local function gameFrame(x, y, w, h)
	local c = L(50 - FRAME_CROP)
	local k = FRAME_CROP / 50
	local f = ART.frame
	tiled(f .. "Middle.tga", x + L(12), y + L(12), w - L(24), h - L(24), L(50))
	drawImageUV(f .. "Top.tga", x + c, y, w - 2 * c, c, 0, k, 1, 1)
	drawImageUV(f .. "Bottom.tga", x + c, y + h - c, w - 2 * c, c, 0, 0, 1, 1 - k)
	drawImageUV(f .. "Left.tga", x, y + c, c, h - 2 * c, k, 0, 1, 1)
	drawImageUV(f .. "Right.tga", x + w - c, y + c, c, h - 2 * c, 0, 0, 1 - k, 1)
	drawImageUV(f .. "Top_Left.tga", x, y, c, c, k, k, 1, 1)
	drawImageUV(f .. "Top_Right.tga", x + w - c, y, c, c, 0, k, 1 - k, 1)
	drawImageUV(f .. "Bottom_Left.tga", x, y + h - c, c, c, k, 0, 1, 1 - k)
	drawImageUV(f .. "Bottom_Right.tga", x + w - c, y + h - c, c, c, 0, 0, 1 - k, 1 - k)
end
-- the rim's inner edge lies 20 pixels in from the cropped frame's edge: the text and the
-- buttons keep this far in
local GAME_WINDOW_PAD_X, GAME_WINDOW_PAD_Y = 40, 32

-- The players' colours by colour index (the HUD's Top Panel/Player<n>.tga, as the in-game texts
-- draw them; 0xAABBGGRR)
local PLAYER_COLOURS = { [0] = 0xFFC8C8C8, 0xFFBB6172, 0xFF4AC6D4, 0xFF3732E2, 0xFF399B5D, 0xFFAD5BD4, 0xFF3763CC, 0xFFB6A067, 0xFF204AB4 }
function playerColour(i) return PLAYER_COLOURS[i] or WHITE end

-- An AI General's portrait by its PLAYER blueprint (GENERAL_PORTRAIT), or nil
local portraitByGeneral = nil
function generalPortrait(blueprint)
	if not portraitByGeneral then
		portraitByGeneral = {}
		for _, g in ipairs(getGenerals()) do
			if g.portrait and g.portrait ~= "" then portraitByGeneral[g.blueprint] = g.portrait end
		end
	end
	return portraitByGeneral[blueprint]
end
-- the HUD's bottom panels (ClientUIScript.lua, in unscaled pixels): the selection panel at the
-- left (330 x 326), the minimap's at the right (345 x 343). A window at the bottom of the
-- screen stays between them, or above them where there is no room.
local HUD_LEFT_W, HUD_LEFT_H, HUD_RIGHT_W, HUD_RIGHT_H = 330, 326, 345, 343

-- The text windows, oldest first, so the newest is drawn on top and takes a click first. As
-- WKB.exe's CGameTextWindow (0x77ee60, 0x77e540; RE repo docs/re/campaign-comparison.md): 540
-- pixels wide and centred, its bottom a tenth of the screen above the bottom (PUT_AT_BOTTOM_OF_SCREEN)
-- or its top just below the middle; the lines centred, wrapped at PIXEL_WIDTH less 12; at least
-- 120 high; the buttons 180 x 30 spread evenly along the bottom in the order of their x; Enter
-- presses the newest window's only button, or its Close
-- (the campaign windows' constants in one table: the main chunk is near Lua's 200 locals)
local CAMPAIGN_UI = { gtwWidth = 540, objActive = 0xFF5BA7B3, objInactive = 0xFFBCA19A }
local function drawGameTextWindows(blocked)
	local windows = getGameWindows()
	local layout = {}
	for i, win in ipairs(windows) do
		local w = math.min(L(CAMPAIGN_UI.gtwWidth), W - L(20))
		local px = L(24)
		-- an AI General's message: its portrait at the left, its name as the title (WKB.exe's
		-- "|<colour><name>|" first line; wkbai's)
		local portrait = win.general ~= "" and generalPortrait(win.general) or nil
		local textX = portrait and (L(64) + L(12)) or 0
		local titleH = win.title ~= "" and (fontHeight(FONT_BUTTON, S) + L(6)) or 0
		local wrapW = math.min(L(math.max(win.width, 100) - 12), w - 2 * px) - textX
		local lines = wrapText(FONT_GAME_TEXT, win.text, wrapW)
		local lineH = math.max(L(15), fontHeight(FONT_GAME_TEXT, S))
		local textH = math.max(titleH + #lines * lineH, portrait and L(80) or 0)
		local h = math.max(L(120), L(22) + textH + L(50))
		local x = math.floor((W - w) / 2)
		local y = win.atBottom and math.floor(H - H * 0.104 - h) or math.floor(H * 0.479)
		y = math.max(L(10), math.min(y, H - h - L(6)))
		layout[i] = { x = x, y = y, w = w, h = h, lines = lines, lineH = lineH, px = px,
			portrait = portrait, textX = textX, titleH = titleH }
		reportGameWindowArea(x, y, w, h, win.modal)
	end
	-- the topmost window under the mouse (or a modal one) gets the clicks
	local top = nil
	for i = #windows, 1, -1 do
		local l = layout[i]
		if inside(l.x, l.y, l.w, l.h) or windows[i].modal then top = i break end
	end
	for i, win in ipairs(windows) do
		local l = layout[i]
		gameFrame(l.x, l.y, l.w, l.h)
		local ty = l.y + L(22)
		local areaX, areaW = l.x + l.px + l.textX, l.w - 2 * l.px - l.textX
		if l.portrait then
			drawImage(l.portrait, l.x + l.px, ty, L(64), L(80))
		end
		if win.title ~= "" then
			drawText(FONT_BUTTON, areaX + (areaW - textWidth(FONT_BUTTON, win.title, S)) / 2, ty, win.title, playerColour(win.titleColour), S)
			ty = ty + l.titleH
		end
		for _, line in ipairs(l.lines) do
			drawText(FONT_GAME_TEXT, math.floor(areaX + (areaW - textWidth(FONT_GAME_TEXT, line, S)) / 2), ty, line, GAME_TEXT_COLOUR, S)
			ty = ty + l.lineH
		end
		-- the buttons: in the order of their x, 180 x 30, spread evenly, 10 pixels above the bottom
		local order = {}
		for bi, b in ipairs(win.buttons) do
			if b.text ~= "" then order[#order + 1] = bi end
		end
		table.sort(order, function(a, b) return win.buttons[a].x < win.buttons[b].x end)
		local n = #order
		local bw, bh = math.min(L(180), math.floor((l.w - L(20)) / math.max(n, 1))), L(30)
		local gap = (l.w - n * bw) / (n + 1)
		local saved = mouse.blocked
		mouse.blocked = blocked or (top ~= i)
		for k, bi in ipairs(order) do
			local b = win.buttons[bi]
			local bx = math.floor(l.x + gap + (k - 1) * (bw + gap))
			local by = l.y + l.h - L(40)
			if button(b.text, bx, by, bw, bh, b.enabled) then
				request("gtw_button", win.id .. "," .. (bi - 1))
			end
		end
		mouse.blocked = saved
	end
	-- Enter: the newest window's only button, or its Close (WKB.exe 0x64f91a)
	local newest = windows[#windows]
	if newest and not blocked and (isKeyPressed("Return") or isKeyPressed("Keypad Enter")) then
		local pick = nil
		local shown = 0
		for bi, b in ipairs(newest.buttons) do
			if b.text ~= "" then shown = shown + 1 pick = pick or bi end
		end
		if shown ~= 1 then
			pick = nil
			for bi, b in ipairs(newest.buttons) do
				if b.close then pick = bi break end
			end
		end
		if pick and newest.buttons[pick].enabled then
			request("gtw_button", newest.id .. "," .. (pick - 1))
		end
	end
end

-- The mission objectives (MISSION_OBJECTIVES): opened with the top bar's button or O. Each
-- shown entry with the original's bullet (Interface\InGame\Bullet point.tga; an inactive one,
-- done or failed, greyed with Inactive Bullet point.tga)
local objectivesOpen = false
local objectivesSeen = 0
function FE_ToggleObjectives()
	if getObjectives() then objectivesOpen = not objectivesOpen end
end
-- whether there is news the player hasn't looked at (the top bar's button flashes)
function FE_ObjectivesNews()
	local o = getObjectives()
	return o ~= nil and o.changed ~= objectivesSeen and not objectivesOpen
end

-- As WKB.exe's (RE repo docs/re/campaign-comparison.md): 600 x 440 in the middle of the screen,
-- the title, "Objectives", the map picture (SET_ACTIVE_MISSION_OBJECTIVES_MAP_GRAPHIC) in a
-- 300 x 300 square at the left, the entries in a column at the right (gold, inactive ones grey
-- blue), OK below; Enter closes it. The text windows are hidden while it is open.
local function drawObjectives(blocked)
	local o = getObjectives()
	if not o then objectivesOpen = false return end
	if not objectivesOpen then return end
	objectivesSeen = o.changed
	local w, h = math.min(L(600), W - L(20)), math.min(L(440), H - L(20))
	local x, y = math.floor((W - w) / 2), math.floor((H - h) / 2)
	reportGameWindowArea(x, y, w, h, true)
	gameFrame(x, y, w, h)
	centredText(FONT_TITLE, o.title, x, y + L(18), w, L(44), 0xFF9CE6F0)
	centredText(FONT_BUTTON, T("MISSION_OBJECTIVES_OBJECTIVES"), x, y + L(62), w, L(24), 0xFF9CE6F0)
	local mapX, mapY, mapS = x + L(30), y + L(92), math.min(L(300), h - L(150))
	if o.map and o.map ~= "" then
		drawImage(o.map, mapX, mapY, mapS, mapS)
	end
	local colX = mapX + mapS + L(30)
	local colW = x + w - L(30) - colX
	local lineH = fontHeight(FONT_BUTTON, S) + L(2)
	local ty = mapY
	for _, e in ipairs(o.entries) do
		local bullet = e.inactive and "Interface\\InGame\\Inactive Bullet point.tga" or "Interface\\InGame\\Bullet point.tga"
		drawImage(bullet, colX, ty + (lineH - L(12)) / 2, L(12), L(12))
		for _, line in ipairs(wrapText(FONT_BUTTON, e.text, colW - L(20))) do
			if ty + lineH > y + h - L(60) then break end
			drawText(FONT_BUTTON, colX + L(20), ty, line, e.inactive and CAMPAIGN_UI.objInactive or CAMPAIGN_UI.objActive, S)
			ty = ty + lineH
		end
		ty = ty + L(6)
	end
	local saved = mouse.blocked
	mouse.blocked = blocked
	if button(T("BUTTON_OK"), x + (w - L(150)) / 2, y + h - L(55), L(150), L(35)) or (not blocked and (isKeyPressed("Return") or isKeyPressed("Keypad Enter"))) then
		objectivesOpen = false
	end
	mouse.blocked = saved
end

---------------------------------------------------------------------------- Diplomacy
-- The top bar's Diplomacy, Global Diplomacy and Tributes windows (WKB.exe's CDiplomacyWnd,
-- CDiplomaticReportWnd and TributesWnd, docs/engine/diplomacy.md), in the game windows' frame.
local DIPLO = "Interface\\InGame\\Diplomacy\\"
diplomacyTooltip = nil

-- A tooltip at the mouse: the text on a dark box
local function drawTooltip(text)
	local tw, th = textWidth(FONT_LIST, text, S), fontHeight(FONT_LIST, S)
	local x = math.min(mouse.x + L(16), W - tw - L(12))
	local y = math.min(mouse.y + L(20), H - th - L(8))
	drawRect(x - L(5), y - L(3), tw + L(10), th + L(6), 0xE0101010)
	drawFrame(x - L(5), y - L(3), tw + L(10), th + L(6), 0xFF5A7A8C, 1)
	drawText(FONT_LIST, x, y, text, 0xFF9CE6F0, S)
end
local diplomacyOpen = 0          -- 0 none, 1 Diplomacy, 2 Global Diplomacy, 3 Tributes
local pending = {}               -- Diplomacy: player id -> { status = i, offer = i or -1 } not sent yet
local tributeAmounts = {}        -- Tributes: player id -> item -> amount

function FE_ToggleDiplomacyWindow(window)
	local n = window + 1
	diplomacyOpen = (diplomacyOpen == n) and 0 or n
	pending, tributeAmounts = {}, {}
	if diplomacyOpen ~= 0 then request("diplomacy_seen", tostring(window)) end
end

local function playerFlag(p, x, y)
	drawImage(DIPLO .. "Player Flag " .. (p.colour or 0) .. ".tga", x, y, L(36), L(18))
end

-- A window in the middle of the screen, with its title; returns its inner box
local function diplomacyFrame(title, w, h)
	local x, y = math.floor((W - w) / 2), math.floor(math.max(L(100), (H - h) / 2 - L(60)))
	reportGameWindowArea(x, y, w, h, false)
	gameFrame(x, y, w, h)
	centredText("Morpheus 30", title, x, y + L(GAME_WINDOW_PAD_Y) - L(4), w, L(34), 0xFF9CE6F0)
	return x + L(GAME_WINDOW_PAD_X), y + L(GAME_WINDOW_PAD_Y) + L(40), w - 2 * L(GAME_WINDOW_PAD_X), y + h - L(GAME_WINDOW_PAD_Y)
end

-- A status button of the Diplomacy window: 32 x 32, the status's image (_Depressed when it is
-- the present status, _Disabled when it can't be clicked); an offer's overlay (Accept Offer,
-- Cancel Offer) blinking. Returns whether it was clicked.
local function statusButton(status, x, y, mode, enabled, tooltip)
	local s = L(32)
	local hot = enabled and hovered(x, y, s, s)
	local suffix = ""
	if mode == "Current" then suffix = "_Depressed" elseif not enabled then suffix = "_Disabled" end
	drawImage(DIPLO .. status .. suffix .. ".tga", x, y, s, s)
	local blink = math.floor(getTime() / 0.9) % 2 == 0
	if mode == "Accept" and blink then drawImage(DIPLO .. "Accept Offer.tga", x, y, s, s) end
	if mode == "Cancel" and blink then drawImage(DIPLO .. "Cancel Offer.tga", x, y, s, s) end
	if hot then
		drawFrame(x, y, s, s, 0xFF9CE6F0, 1)
		diplomacyTooltip = getText(mode .. "_" .. status)
	end
	return hot and mouse.released
end

-- The Diplomacy window: a row per other player (its flag, name and a button per status). The
-- buttons' meanings (WKB.exe 0x775e48): the present status (Current); a worse one (Change: war
-- or ending an alliance, set at once on Send); the status offered to it (Cancel); the status it
-- offers (Accept); another better one (Offer). Send sends the changes, Cancel closes, Reset
-- forgets them.
local function drawDiplomacyWindow(d, blocked)
	local others = {}
	for i = 2, #d.players do others[#others + 1] = d.players[i] end
	local n = #d.statuses
	local rowH = L(36)
	local w = L(40) + L(44) + L(250) + n * L(40) + 2 * L(GAME_WINDOW_PAD_X)
	local h = L(GAME_WINDOW_PAD_Y) * 2 + L(40) + #others * rowH + L(50)
	local ix, iy, iw, ibottom = diplomacyFrame(T("INGAME_DIPLOMACY"), w, h)
	local saved = mouse.blocked
	mouse.blocked = blocked
	diplomacyTooltip = nil
	local changed = false
	for r, p in ipairs(others) do
		local y = iy + (r - 1) * rowH
		local pend = pending[p.id] or {}
		local cur = pend.status or p.status
		local mine = pend.offer
		if mine == nil then mine = p.myOffer end
		playerFlag(p, ix, y + L(7))
		drawText(FONT_LIST, ix + L(44), y + L(8), p.name, playerColour(p.colour), S)
		for i = 0, n - 1 do
			local mode
			if i == cur then mode = "Current"
			elseif i > cur then mode = "Change"
			elseif i == mine then mode = "Cancel"
			elseif i == p.theirOffer then mode = "Accept"
			else mode = "Offer" end
			local bx = ix + L(44) + L(250) + i * L(40)
			if statusButton(d.statuses[i + 1], bx, y, mode, d.canChange and mode ~= "Current", nil) then
				local e = pending[p.id] or {}
				if mode == "Offer" then e.offer = i
				elseif mode == "Cancel" then e.offer = -1
				elseif mode == "Accept" or mode == "Change" then e.status = i; if e.offer and e.offer >= i then e.offer = -1 end end
				pending[p.id] = e
			end
		end
		local e = pending[p.id]
		if e and ((e.status ~= nil and e.status ~= p.status) or (e.offer ~= nil and e.offer ~= p.myOffer)) then changed = true end
	end
	if #others == 0 then centredText(FONT_LIST, T("FRONT_END_CHAT_SINGLE_PLAYER_GAME"), ix, iy, iw, rowH, GREY) end
	-- Send (OK while nothing changed), Cancel, Reset Changes
	-- three buttons in a row, as wide as the window allows
	local bw, bh, by = math.min(L(150), (iw - L(20)) / 3), L(28), ibottom - L(30)
	local cx, gap = ix + iw / 2, math.min(L(150), (iw - L(20)) / 3) + L(10)
	if button(T(changed and "BUTTON_SEND" or "BUTTON_OK"), cx - gap - bw / 2, by, bw, bh) then
		for id, e in pairs(pending) do
			for _, p in ipairs(others) do
				if p.id == id then
					if e.status ~= nil and e.status ~= p.status then request("diplomacy_status", id .. "," .. e.status) end
					if e.offer ~= nil and e.offer ~= p.myOffer then request("diplomacy_offer", id .. "," .. e.offer) end
				end
			end
		end
		pending = {}
		diplomacyOpen = 0
	end
	if button(T("BUTTON_CANCEL"), cx - bw / 2, by, bw, bh) then pending = {}; diplomacyOpen = 0 end
	if button(T("BUTTON_RESET_CHANGES"), cx + gap - bw / 2, by, bw, bh, changed) then pending = {} end
	mouse.blocked = saved
	if diplomacyTooltip then drawTooltip(diplomacyTooltip) end
end

-- Global Diplomacy (a Tavern): every pair of players once, as the status's image (WKB.exe
-- 0x779ef0: a row per player, a cell for each player after it)
local function drawReportWindow(d, blocked)
	local players = d.players
	local np = #players
	local rowH = L(36)
	local w = L(44) + L(250) + math.max(1, np - 1) * L(40) + 2 * L(GAME_WINDOW_PAD_X)
	local h = L(GAME_WINDOW_PAD_Y) * 2 + L(40) + L(26) + np * rowH + L(50)
	local ix, iy, iw, ibottom = diplomacyFrame(T("INGAME_DIPLOMATIC_REPORT"), w, h)
	local saved = mouse.blocked
	mouse.blocked = blocked
	diplomacyTooltip = nil
	-- the columns' flags
	for j = 2, np do playerFlag(players[j], ix + L(44) + L(250) + (j - 2) * L(40) - L(2), iy) end
	iy = iy + L(26)
	for i, p in ipairs(players) do
		local y = iy + (i - 1) * rowH
		playerFlag(p, ix, y + L(7))
		drawText(FONT_LIST, ix + L(44), y + L(8), p.name, playerColour(p.colour), S)
		for j = i + 1, np do
			local status = d.relations[(i - 1) * np + j]
			if status and status >= 0 then
				local cx = ix + L(44) + L(250) + (j - 2) * L(40)
				drawImage(DIPLO .. d.statuses[status + 1] .. ".tga", cx, y, L(32), L(32))
				if hovered(cx, y, L(32), L(32)) then diplomacyTooltip = d.statuses[status + 1] end
			end
		end
	end
	if button(T("BUTTON_OK"), ix + (iw - L(150)) / 2, ibottom - L(30), L(150), L(28)) then diplomacyOpen = 0 end
	mouse.blocked = saved
	if diplomacyTooltip then drawTooltip(diplomacyTooltip) end
end

-- Tributes (a Trading Post): a row per other player, a column per TRIBUTE_ITEM (its icon,
-- Interface\InGame\Tributes\<item>.tga); a left click on a cell gives 10 more (50 with Shift), a
-- right click 10 less, never more than one has (WKB.exe 0x793450). Send gives them all.
local function drawTributesWindow(d, blocked)
	local others = {}
	for i = 2, #d.players do others[#others + 1] = d.players[i] end
	local items = d.tributes
	local rowH, cellW = L(36), L(90)
	local w = L(44) + L(220) + #items * cellW + 2 * L(GAME_WINDOW_PAD_X)
	local h = L(GAME_WINDOW_PAD_Y) * 2 + L(40) + L(46) + #others * rowH + L(50)
	local ix, iy, iw, ibottom = diplomacyFrame(T("INGAME_TRIBUTES"), w, h)
	local saved = mouse.blocked
	mouse.blocked = blocked
	-- what is left to give of each
	local left = {}
	for _, t in ipairs(items) do
		local given = 0
		for _, a in pairs(tributeAmounts) do given = given + (a[t.item] or 0) end
		left[t.item] = math.max(0, math.floor(t.have) - given)
	end
	for k, t in ipairs(items) do
		local cx = ix + L(44) + L(220) + (k - 1) * cellW
		drawImage("Interface\\InGame\\Tributes\\" .. t.name .. ".tga", cx + (cellW - L(32)) / 2, iy, L(32), L(32))
		centredText(FONT_LIST, tostring(left[t.item]), cx, iy + L(32), cellW, L(14), GREY)
	end
	iy = iy + L(46)
	local any = false
	for r, p in ipairs(others) do
		local y = iy + (r - 1) * rowH
		playerFlag(p, ix, y + L(7))
		drawText(FONT_LIST, ix + L(44), y + L(8), p.name, playerColour(p.colour), S)
		tributeAmounts[p.id] = tributeAmounts[p.id] or {}
		local a = tributeAmounts[p.id]
		for k, t in ipairs(items) do
			local cx = ix + L(44) + L(220) + (k - 1) * cellW + L(5)
			local amount = a[t.item] or 0
			if amount > 0 then any = true end
			local hot = not mouse.blocked and inside(cx, y + L(2), cellW - L(10), L(28))
			threeSlice(ART.button, hot and "_High" or "", BUTTON_RIM, cx, y + L(2), cellW - L(10), L(28))
			centredText(FONT_LIST, tostring(amount), cx, y + L(2), cellW - L(10), L(28), amount > 0 and WHITE or GREY)
			if hot and mouse.released then
				local step = isShiftHeld() and 50 or 10
				a[t.item] = amount + math.min(step - amount % step, left[t.item])
			elseif hot and isMouseReleased(3) then
				a[t.item] = math.max(0, amount - 10)
			end
		end
	end
	-- three buttons in a row, as wide as the window allows
	local bw, bh, by = math.min(L(150), (iw - L(20)) / 3), L(28), ibottom - L(30)
	local cx, gap = ix + iw / 2, math.min(L(150), (iw - L(20)) / 3) + L(10)
	if button(T("BUTTON_SEND"), cx - gap - bw / 2, by, bw, bh, any) then
		for id, a in pairs(tributeAmounts) do
			for item, amount in pairs(a) do
				if amount > 0 then request("tribute", id .. "," .. item .. "," .. amount) end
			end
		end
		tributeAmounts = {}
		diplomacyOpen = 0
	end
	if button(T("BUTTON_CLEAR_TRIBUTES"), cx - bw / 2, by, bw, bh, any) then tributeAmounts = {} end
	if button(T("BUTTON_CANCEL"), cx + gap - bw / 2, by, bw, bh) then tributeAmounts = {}; diplomacyOpen = 0 end
	mouse.blocked = saved
end

-- The notices (WKB.exe's message log: an offer, a change, a tribute), in the colour of the
-- player concerned, fading after a few seconds, under the top bar
local function drawNotices(d)
	local y = math.max(96, L(96))
	for _, n in ipairs(d.notices) do
		local alpha = n.age < 8 and 255 or math.max(0, math.floor(255 * (10 - n.age) / 2))
		if alpha > 0 then
			local colour = (playerColour(n.colour) & 0x00FFFFFF) | (alpha << 24)
			local tw = textWidth(FONT_BUTTON, n.text, S)
			drawText(FONT_BUTTON, math.floor((W - tw) / 2) + 1, y + 1, n.text, (alpha << 24), S)
			drawText(FONT_BUTTON, math.floor((W - tw) / 2), y, n.text, colour, S)
			y = y + fontHeight(FONT_BUTTON, S) + L(4)
		end
	end
end

local function drawDiplomacyWindows(blocked)
	local d = getDiplomacy()
	drawNotices(d)
	if diplomacyOpen == 0 then return end
	if not d.enabled[diplomacyOpen] then diplomacyOpen = 0 return end
	if diplomacyOpen == 1 then drawDiplomacyWindow(d, blocked)
	elseif diplomacyOpen == 2 then drawReportWindow(d, blocked)
	else drawTributesWindow(d, blocked) end
end

local function drawGameWindows()
	-- under the in-game menu they get no clicks
	local blocked = mouse.blocked or #stack > 0
	-- at a whole-number scale (S, and so L and the fonts, for these windows only)
	local menuScale = S
	S = gameWindowScale(menuScale)
	drawDiplomacyWindows(blocked)
	-- as WKB.exe's: the text windows are hidden under the menus and the objectives
	if not objectivesOpen and #stack == 0 then drawGameTextWindows(blocked) end
	drawObjectives(blocked)
	S = menuScale
end

---------------------------------------------------------------------------- Entry points

-- Called by the program every frame; place is "menu" (main menu) or "game"
function FE_Frame(place)
	W, H = getWindowWidth(), getWindowHeight()
	S = H / 1080
	mouse.x, mouse.y = getMouseX(), getMouseY()
	-- SDL's button numbers: 1 is the left button
	mouse.down, mouse.pressed, mouse.released = isMouseDown(1), isMousePressed(1), isMouseReleased(1)
	mouse.wheel = getMouseWheel()
	mouse.blocked = isMouseOverOtherUi()
	-- the mouse cursor the menus want (the campaign map's attack cursor), the arrow if none
	menuCursor = ""

	if place == "game" then drawGameWindows() end
	if place == "menu" and #stack == 0 then
		push("main")
		if languageQuestion() then push("language") end
	end
	if #stack == 0 then setMenuCursor("") return end

	local name = stack[#stack]
	local screen = Screens[name]
	-- the help: the screen shown (F1 over nothing opens its page)
	FE_Help.screen = name
	setHelpScreen("ui/frontend/" .. (screen.help or name))
	if place == "game" then
		-- the screens opened from the in-game menu draw over the dimmed game
		if name ~= "ingame" then drawRect(0, 0, W, H, DIM) end
	elseif screen.background then
		screen.background()
	end
	-- while a dialog is up, the screen below gets no clicks
	local blocked = mouse.blocked
	if dialog then mouse.blocked = true end
	screen.draw()
	mouse.blocked = blocked
	if dialog then drawDialog() end
	if notice then
		if getTime() > notice.until_ then
			notice = nil
		else
			local nw, nh = L(440), L(90)
			local nx, ny = (W - nw) / 2, H - L(200)
			goldFrame(nx, ny, nw, nh)
			centredText(FONT_TEXT, notice.text, nx, ny + L(30), nw, L(30), 0xFF9CE6F0)
		end
	end

	-- Esc goes back (Options handles it itself, as Cancel)
	if isKeyPressed("Escape") and name ~= "options" and not openedThisFrame then
		if dialog then dialog = nil
		elseif screen.onEscape then screen.onEscape()
		elseif name ~= "main" then pop() end
	end
	openedThisFrame = false
	setMenuCursor(menuCursor)
end

-- In game: the menu is showing
function FE_IsOpen()
	return #stack > 0
end

function FE_Open(name)
	-- "select:<level>" (tests, after "skirmish"): the lobby's map chosen ("8 Player Isle of Skye.wkbai")
	local chosenLevel = string.match(name, "^select:(.+)$")
	if chosenLevel then
		resetSlots(chosenLevel)
		request("select_level", chosenLevel)
		return
	end
	-- "screen.tab" opens a screen at one of its tabs (tests)
	local screenName, tab = string.match(name, "^([^.]+)%.(.+)$")
	-- (and "mphost.<tab>": the multiplayer host's lobby the same way)
	if screenName == "skirmish" or screenName == "mphost" then
		name = screenName
		-- "skirmish.weather:seasons=1,weatherStability=4" (tests): settings set first
		local settings
		tab, settings = string.match(tab, "^([^:]*):?(.*)$")
		for k, v in string.gmatch(settings, "(%w+)=(%-?%d+)") do skirmish.settings[k] = tonumber(v) end
		skirmish.tab = (tab == "settings") and 2 or (tab == "weather") and 3 or (tab == "wind") and 4 or (tab == "army") and 5 or 1
	end
	-- "mpload.<save game>" (tests): host that save game, starting by itself once every guest has a
	-- place or after 20 seconds alone
	if screenName == "mpload" then
		name = screenName
		mpLoad.save = tab
		mpLoad.autoStart = getTime()
	end
	-- "generaleditor.<name>" (tests): a random general of that name, saved
	if screenName == "generaleditor" then
		name = screenName
		editor.testSave = tab
	end
	-- "multiplayer.games" (tests): the multiplayer page at its list of games to join
	if screenName == "multiplayer" then
		name = screenName
		if tab == "games" then openGamesTab() end
	end
	-- "load.replays": Load Game at its Replays tab; "load.rename=<name>" with the rename dialog of
	-- the newest recording open, that name typed in; "load.renamed=<name>" renamed so (tests)
	if screenName == "load" then
		name = screenName
		loadState.tab = 4
		local how, newName = string.match(tab, "^(rename%a*)=(.*)$")
		if how then loadState.testRename = { newName, how == "renamed" } end
	end
	-- "campaignmap.<profile>": the campaign map of a profile; "campaignplay.<profile>|<node>" (test
	-- runs) the map, then the node played with its intro steps
	if screenName == "campaignmap" then
		name = screenName
		campaign.profile = tab
	end
	if screenName == "campaignplay" then
		name = "campaignmap"
		local profile, node = string.match(tab, "^(.*)|(.-)$")
		campaign.profile, campaign.pendingPlay = profile or tab, node
		campaign.steps, campaign.playing, campaign.story = {}, nil, nil
	end
	-- "options.<page id>": the Options screen at that page; then (tests) "options.set=<id>=<text>"
	-- types a text option's value, "options.save" presses OK without closing
	if screenName == "options" then
		name = screenName
		local id, text = string.match(tab, "^set=([^=]+)=(.*)$")
		if id then
			setOptionText(id, text)
			optionsState.texts[id] = nil
			return
		elseif tab == "save" then
			saveOptions()
			return
		end
		-- "options.bind=<action id>=<slot>=<key>" (tests): a key given to an action as if pressed on
		-- the Keyboard page (asking when it clashes); "options.capture=<action id>=<slot>": waiting
		-- for one
		local bindId, bindSlot, bindKey = string.match(tab, "^bind=([^=]+)=(%d)=(.*)$")
		if bindId then
			applyKeyBinding(bindId, tonumber(bindSlot), bindKey)
			return
		end
		-- "options.keyscroll=<rows>" (tests): the Keyboard page scrolled down
		local keyScroll = string.match(tab, "^keyscroll=(%d+)$")
		if keyScroll then
			keyState.scroll = tonumber(keyScroll)
			return
		end
		local capId, capSlot = string.match(tab, "^capture=([^=]+)=(%d)$")
		if capId then
			startKeyCapture(capId, tonumber(capSlot))
			return
		end
		for i, p in ipairs(getOptionPages()) do
			if p.id == tab then optionsState.page = i end
		end
	end
	if #stack == 0 or stack[#stack] ~= name then push(name) end
	openedThisFrame = true
end

function FE_Close()
	stack = {}
	dialog = nil
	activeDrag = nil
end

-- The window's close button (Alt+F4, the taskbar's Close): the Exit question of the menu showing,
-- Yes quits. In game the program opened the in-game menu for it (closeOnNo): No closes it again.
function FE_AskQuit(place, closeOnNo)
	if place == "game" then
		if #stack == 0 then push("ingame") end
		confirm(T("IN_GAME_Exit_Application") .. "?", function() request("quit") end)
		if closeOnNo then
			dialog.buttons[2][2] = function() dialog = nil; stack = {} end
		end
	else
		if #stack == 0 then push("main") end
		confirm(T("FRONT_END_EXIT_ARE_YOU_SURE"), function() request("quit") end)
	end
	return true
end

-- The open screen's name, or nil (hot reload reopens it)
function FE_Top()
	return stack[#stack]
end

-- For mods: the scripts in a mod's Lua\FrontEnd folder run after this one (in name order) and
-- reach the menus through this table. A mod adds a screen with UI.Screens.<name> = { draw = ... }
-- and opens it with UI.push("<name>"); it adds a main menu entry to MainMenuItems.
UI = {
	Screens = Screens, push = push, pop = pop,
	button = button, panel = panel, title = title, listBox = listBox, hovered = hovered,
	X = X, Y = Y, L = L, scale = function() return S end, size = function() return W, H end,
	T = T, background = sunsetBackground,
	fonts = { title = FONT_TITLE, button = FONT_BUTTON, smallButton = FONT_SMALL_BUTTON, list = FONT_LIST, text = FONT_TEXT },
	colours = { white = WHITE, grey = GREY, yellow = YELLOW },
}
