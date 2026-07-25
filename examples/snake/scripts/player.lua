-- scripts/player.lua
local Player = {}

function Player:Update(deltaTime)
  local player = self.node
  local movement = Vec2.zero()
   
  if Input.KeyDown(Keys.W) then movement.y = movement.y + 1.0 end
  if Input.KeyDown(Keys.S) then movement.y = movement.y - 1.0 end
  if Input.KeyDown(Keys.A) then movement.x = movement.x - 1.0 end
  if Input.KeyDown(Keys.D) then movement.x = movement.x + 1.0 end

  player.transform:Translate(movement:normalized() * 200 * deltaTime)
  
  local scene = Scene.GetCurrent()
  local viewport = scene.camera:GetViewport()
  local position = player.transform:GetPosition()
  
  local cx = math.floor(position.x / viewport.x) * viewport.x
  local cy = math.floor(position.y / viewport.y) * viewport.y
  scene.camera:SetPosition(Vec2.new(cx, cy))
end

function Player:OnCollide(other)   
   if other.name ~= "Apple" then
      return
   end
   
   -- other.sprite:SetColor(Color.FromRGB(math.random(), math.random(), math.random()))
   -- other.transform:SetPosition(Vec2.new(math.random(0, 1000), math.random(0, 1000)))
end

return Player
