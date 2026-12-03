print("starting UI elements...")
Screen.setMode(NTSC, 704, 448, CT24, INTERLACED, FIELD)
_X=704--screen W
_Y=448--screen H
_HX=_X/2-- half _X
_HY=_Y/2--half _Y

IMG = {
  Graphics.loadImage("aclauncher/data/bg.png"),
}
Graphics.setImageFilters(IMG[1], LINEAR)

Font.ftInit()
FNT = {
  Font.ftLoad("aclauncher/fnt/JetBrainsMono-Bold.ttf"),
  Font.ftLoad("aclauncher/fnt/JetBrainsMono-Medium.ttf"),
  Font.ftLoad("aclauncher/fnt/namco.ttf"),
}
