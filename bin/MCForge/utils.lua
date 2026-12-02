function DoBindKelf(P, port, slot)
  local fd = System.openFile(P, O_RDONLY)
  if fd > 0 then
    local size = System.sizeFile(fd)
    if (size > 4096) then
      local buf, rdlen = System.readFile(fd, size)
      if rdlen == size then
        Secr.downloadfile(port, slot, buf)
      end
    end
    System.closeFile(fd)
  end
  return false
end

function GetErrorForCardAuth(R)
  MR = (R >> 8) & 0xFF; -- main reason
  LR = R & 0xFF; -- lesser reason
  N = ""
  if MR ~= 0xAE then
    if MR == 0xF0 and LR == 0xA0 then N = "(Memcard Rejected the utilized keys)" end
    return ("Memory Card CMD: %02X, subcmd %02X %s"):format(MR, LR, N)
  end
  if R == 0xAE00 then return "Card response verification failed" end
  return nil
end


function CLAMP(a, MIN, MAX)
  if a < MIN then return MIN end
  if a > MAX then return MAX end
  return a
end

function CYCLE_CLAMP(a, MIN, MAX)
  if a < MIN then return MAX end
  if a > MAX then return MIN end
  return a
end
