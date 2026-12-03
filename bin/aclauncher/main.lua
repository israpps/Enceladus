dofile("aclauncher/ui.lua")

while true do
  Screen.clear(Color.new(128,100,100))
  Graphics.drawScaleImage(IMG[1], 0, 0, 704, 448, Color.new(200,0,200))
  Font.ftPrint(FNT[1], _HX, _HY, ALIGN_HCENTER, _X, _Y, "ACLAUNCHER")
  Screen.flip()
end
