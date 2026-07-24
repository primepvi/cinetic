-- scripts/player.lua
local Player = {}

function Player:Update(deltaTime)
  local movement = Vec2.new(0, 0)
   
  if Input.KeyDown(Keys.W) then
    movement.y = movement.y + 1.0
  end

  if Input.KeyDown(Keys.S) then
    movement.y = movement.y - 1.0
  end

  if Input.KeyDown(Keys.A) then
    movement.x = movement.x - 1.0
  end

  if Input.KeyDown(Keys.D) then
    movement.x = movement.x + 1.0
  end

  movement = Vec2.scale(movement:normalize(), 200 * deltaTime)

  local player = self.Node
  player.transform.position = player.transform.position + movement

  local scene = Scene.GetCurrent()
  local cx = math.floor(player.transform.position.x / scene.camera.viewport.x) * scene.camera.viewport.x
  local cy = math.floor(player.transform.position.y / scene.camera.viewport.y) * scene.camera.viewport.y
  scene.camera.position = Vec2.new(cx, cy)
end

function Player:OnCollide(other)   
   if other.name == "Apple" then
      other.sprite.color = Color.FromRGB(math.random(), math.random(), math.random())
      other.transform.position = Vec2.new(math.random(0, 1000), math.random(0, 1000))
   end
end

return Player
