require("utils")
require("ui")

Screen.clear()
Secr.changekey(KEY_COH)
BGCOL=C.BLACK

local A=0
while A < 512 do
  Screen.clear()
  A=A+1
  local l=Color.new(128,128,128,CLAMP(A, 0, 128))
  Font.ftPrint(FNT[1], XM, 60, ALIGN_CENTER, X, Y, "---- MCForge ----", l)
  Font.ftPrint(FNT[3], XM, 80, ALIGN_CENTER, X, Y, "Lua scripted toolset for memory card management", l)
  Font.ftPrint(FNT[3], XM, 140, ALIGN_CENTER, X, Y, "coded by El_isra, Based on enceladus", l)
  Screen.flip()
end

while true do
  Screen.clear(BGCOL)
  Screen.flip()
end
