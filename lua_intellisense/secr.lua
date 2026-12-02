--- @meta
--- @file intellisense metadata corresponding to the `Secr` library for interfacing with secrsif_mechaemu.irx
--- @diagnostic disable

--#region Secr

---@class Secr
Secr = {}

--- Initializes secrsif RPC service, should return 0
---@return integer binding result, 0 on success
function Secr.init() end

--- Performs authorization of the memory card in the specified port, but on failure, specifies the auth command that failed
---@param port integer memcard port
---@param slot integer memcard slot
---@return integer ret indicating operation success or not
---@return ptr rebound buffer to write back into file
function Secr.authcard(port, slot) end

--- Changes the currently loaded keys on the SECRMAN core
---@param key integer key type to select
---@return integer key the key that remains active after this op
function Secr.changekey(key) end

--- binds a KELF/KIRX file to the memory card from the specified port
---@param port integer
---@param slot integer
---@param ptr string readed file buffer to patch out
---@return integer ret operation result
---@return string buffer with bound data
function Secr.downloadfile(port, slot, ptr) end


--#endregion Secr
