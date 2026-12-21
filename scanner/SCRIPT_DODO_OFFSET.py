from LLDB_INIT import lldb, target, process, logger
import json

thread: lldb.SBThread = process.GetSelectedThread()
frame: lldb.SBFrame = thread.GetSelectedFrame()

module: lldb.SBModule = target.GetModuleAtIndex(0)
baseAddr = module.GetObjectFileHeaderAddress().GetLoadAddress(target)
if baseAddr == lldb.LLDB_INVALID_ADDRESS:
    logger.error("[SCRIPT_DODO_OFFSET.py] error get base address")
    exit()
logger.info(f"[SCRIPT_DODO_OFFSET.py] module: {module.GetFileSpec().GetFilename()} base: {hex(baseAddr)}")

dodoAddr = frame.EvaluateExpression("&CVehicle::bAllDodosCheat").GetValueAsUnsigned()

if not dodoAddr:
    for ctx in target.FindSymbols("_ZN8CVehicle14bAllDodosCheatE"):
        dodoAddr = ctx.GetSymbol().GetStartAddress().GetLoadAddress(target)
        break

if not dodoAddr or dodoAddr == lldb.LLDB_INVALID_ADDRESS:
    logger.error("[SCRIPT_DODO_OFFSET.py] error get CVehicle::bAllDodosCheat address")
    exit()

offsetDodo = dodoAddr - baseAddr

error = lldb.SBError()
currentValue = process.ReadUnsignedFromMemory(dodoAddr, 1, error)
if not error.Success():
    logger.error(f"[SCRIPT_DODO_OFFSET.py] error read value: {error.GetCString()}")
    exit()
logger.info(f"[SCRIPT_DODO_OFFSET.py] bAllDodosCheat at {hex(dodoAddr)}, current value: {currentValue}")

book = {
    "bAllDodosCheat_offset": offsetDodo,
    "base_address_debug": baseAddr,
    "bAllDodosCheat_address_debug": dodoAddr,
}

with open("outputScript/offset_of_dodo.json", "w") as f:
    json.dump(book, f, indent=4)

logger.success(f"[SCRIPT_DODO_OFFSET.py] offset = {hex(offsetDodo)} (saved in outputScript/offset_of_dodo.json)")
process.Detach()