-- Stolen abilities that only work in some forms (the server's spec pool lock): their action buttons go dark and
-- the tooltip line naming the forms it needs (SkinTooltips.lua) turns red while the form you are in cannot use them.
-- Messages: POOLCLEAR; POOL;<spell>:<mask>,... (mask: spec bits 2 Beastskin, 4 Courtier, 8 Felstriker,
-- 16 Elementalist, 64 a heal a Courtier can always cast); FORM;<the bits of the form you are in now>.

local pools, form = {}, 0
local HEAL, COURTIER = 64, 4

local function Locked(id)
	local mask = id and pools[id]
	if not mask or mask == 0 or form == 0 then return false end
	if bit.band(mask, form) ~= 0 then return false end
	if bit.band(mask, HEAL) ~= 0 and bit.band(form, COURTIER) ~= 0 then return false end
	return true
end
SkinFormLock_Locked = Locked

local bars = { "ActionButton", "BonusActionButton", "MultiBarBottomLeftButton", "MultiBarBottomRightButton",
	"MultiBarRightButton", "MultiBarLeftButton" }

local function SpellOfButton(button)
	local action = button.action or (ActionButton_GetPagedID and ActionButton_GetPagedID(button))
	if not action then return nil end
	local kind, id = GetActionInfo(action)
	return kind == "spell" and id or nil
end

local function Apply(button)
	local icon = button.icon or _G[button:GetName() .. "Icon"]
	if not icon then return end
	if Locked(SpellOfButton(button)) then
		icon:SetVertexColor(0.3, 0.3, 0.3)
		icon:SetDesaturated(true)
		button.skinFormLocked = true
	elseif button.skinFormLocked then
		button.skinFormLocked = nil
		icon:SetDesaturated(false)
		ActionButton_UpdateUsable(button)
	end
end

local function Refresh()
	for _, bar in ipairs(bars) do
		for index = 1, 12 do
			local button = _G[bar .. index]
			if button then Apply(button) end
		end
	end
end

hooksecurefunc("ActionButton_UpdateUsable", function(button)
	if button and button.GetName and button:GetName() then Apply(button) end
end)

function SkinFormLock_OnMessage(fields)
	local kind = fields[1]
	if kind == "POOLCLEAR" then
		pools = {}
	elseif kind == "POOL" then
		for item in string.gmatch(fields[2] or "", "[^,]+") do
			local id, mask = item:match("^(%d+):(%d+)$")
			if id then pools[tonumber(id)] = tonumber(mask) end
		end
	elseif kind == "FORM" then
		form = tonumber(fields[2]) or 0
	end
	Refresh()
end

local watch = CreateFrame("Frame")
watch:RegisterEvent("ACTIONBAR_SLOT_CHANGED")
watch:RegisterEvent("ACTIONBAR_PAGE_CHANGED")
watch:RegisterEvent("UPDATE_BONUS_ACTIONBAR")
watch:SetScript("OnEvent", Refresh)
