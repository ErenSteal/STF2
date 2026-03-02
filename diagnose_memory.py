import ctypes
from ctypes import wintypes
import time

# Definitions
PROCESS_ALL_ACCESS = 0x1F0FFF
TH32CS_SNAPPROCESS = 0x00000002
TH32CS_SNAPMODULE = 0x00000008
TH32CS_SNAPMODULE32 = 0x00000010

class PROCESSENTRY32(ctypes.Structure):
    _fields_ = [
        ("dwSize", wintypes.DWORD),
        ("cntUsage", wintypes.DWORD),
        ("th32ProcessID", wintypes.DWORD),
        ("th32DefaultHeapID", ctypes.POINTER(ctypes.c_ulong)),
        ("th32ModuleID", wintypes.DWORD),
        ("cntThreads", wintypes.DWORD),
        ("th32ParentProcessID", wintypes.DWORD),
        ("pcPriClassBase", wintypes.LONG),
        ("dwFlags", wintypes.DWORD),
        ("szExeFile", ctypes.c_char * 260)
    ]

class MODULEENTRY32(ctypes.Structure):
    _fields_ = [
        ("dwSize", wintypes.DWORD),
        ("th32ModuleID", wintypes.DWORD),
        ("th32ProcessID", wintypes.DWORD),
        ("GlblcntUsage", wintypes.DWORD),
        ("ProccntUsage", wintypes.DWORD),
        ("modBaseAddr", ctypes.POINTER(ctypes.c_byte)),
        ("modBaseSize", wintypes.DWORD),
        ("hModule", wintypes.HMODULE),
        ("szModule", ctypes.c_char * 256),
        ("szExePath", ctypes.c_char * 260)
    ]

kernel32 = ctypes.windll.kernel32

def get_pid(process_name):
    snapshot = kernel32.CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)
    entry = PROCESSENTRY32()
    entry.dwSize = ctypes.sizeof(PROCESSENTRY32)
    
    if kernel32.Process32First(snapshot, ctypes.byref(entry)):
        while True:
            if entry.szExeFile.decode() == process_name:
                kernel32.CloseHandle(snapshot)
                return entry.th32ProcessID
            if not kernel32.Process32Next(snapshot, ctypes.byref(entry)):
                break
    kernel32.CloseHandle(snapshot)
    return 0

def get_module_base(pid, module_name):
    snapshot = kernel32.CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid)
    entry = MODULEENTRY32()
    entry.dwSize = ctypes.sizeof(MODULEENTRY32)
    
    if kernel32.Module32First(snapshot, ctypes.byref(entry)):
        while True:
            if entry.szModule.decode() == module_name:
                kernel32.CloseHandle(snapshot)
                return ctypes.cast(entry.modBaseAddr, ctypes.c_void_p).value
            if not kernel32.Module32Next(snapshot, ctypes.byref(entry)):
                break
    kernel32.CloseHandle(snapshot)
    return 0

def read_memory(handle, address, size):
    buffer = ctypes.create_string_buffer(size)
    bytes_read = ctypes.c_size_t()
    if kernel32.ReadProcessMemory(handle, ctypes.c_void_p(address), buffer, size, ctypes.byref(bytes_read)):
        return buffer.raw
    return None

def read_uint64(handle, address):
    data = read_memory(handle, address, 8)
    if data:
        return int.from_bytes(data, byteorder='little')
    return 0

def read_uint32(handle, address):
    data = read_memory(handle, address, 4)
    if data:
        return int.from_bytes(data, byteorder='little')
    return 0

def main():
    print("Looking for cs2.exe...")
    pid = get_pid("cs2.exe")
    if not pid:
        print("cs2.exe not found!")
        return

    print(f"Found cs2.exe with PID: {pid}")
    
    process_handle = kernel32.OpenProcess(PROCESS_ALL_ACCESS, False, pid)
    if not process_handle:
        print("Failed to open process!")
        return

    client_base = get_module_base(pid, "client.dll")
    if not client_base:
        print("client.dll not found!")
        return

    print(f"client.dll base: {hex(client_base)}")

    # Offsets (from my verification)
    dwEntityList = 0x24ab1c8
    dwLocalPlayerPawn = 0x2065af0
    dwLocalPlayerController = 0x22f0188
    m_hPlayerPawn = 0x90c
    m_iHealth = 0x354
    m_iTeamNum = 0x3f3

    # Read EntityList
    entity_list_ptr = read_uint64(process_handle, client_base + dwEntityList)
    print(f"EntityList Ptr: {hex(entity_list_ptr)}")

    if not entity_list_ptr:
        print("EntityList pointer is null!")
        return

    # Read LocalPlayerPawn
    local_pawn = read_uint64(process_handle, client_base + dwLocalPlayerPawn)
    print(f"LocalPlayerPawn: {hex(local_pawn)}")

    if local_pawn:
        health = read_uint32(process_handle, local_pawn + m_iHealth)
        team = read_uint32(process_handle, local_pawn + m_iTeamNum)
        print(f"LocalPlayer Health: {health}, Team: {team}")
    else:
        print("LocalPlayerPawn is null, trying controller...")
        local_controller = read_uint64(process_handle, client_base + dwLocalPlayerController)
        print(f"LocalPlayerController: {hex(local_controller)}")
        if local_controller:
             pawn_handle = read_uint32(process_handle, local_controller + m_hPlayerPawn)
             print(f"Pawn Handle: {hex(pawn_handle)}")

    # Iterate Entity List
    print("\nIterating Entity List (First 64)...")
    for i in range(64):
        # Logic: listEntry = entityList + (8 * (i >> 9) + 16)
        list_entry_ptr = read_uint64(process_handle, entity_list_ptr + (8 * (i >> 9) + 16))
        if not list_entry_ptr:
            continue
        
        # Controller: listEntry + 120 * (i & 0x1FF)
        controller_ptr = read_uint64(process_handle, list_entry_ptr + 120 * (i & 0x1FF))
        
        if controller_ptr:
            print(f"[{i}] Controller: {hex(controller_ptr)}")
            
            # Get Pawn Handle
            pawn_handle = read_uint32(process_handle, controller_ptr + m_hPlayerPawn)
            print(f"    Pawn Handle: {hex(pawn_handle)}")
            
            if pawn_handle and pawn_handle != 0xFFFFFFFF:
                # Get Pawn
                # listEntry2 = entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16)
                list_entry2_ptr = read_uint64(process_handle, entity_list_ptr + (8 * ((pawn_handle & 0x7FFF) >> 9) + 16))
                if list_entry2_ptr:
                    pawn_ptr = read_uint64(process_handle, list_entry2_ptr + 120 * (pawn_handle & 0x1FF))
                    print(f"    Pawn: {hex(pawn_ptr)}")
                    if pawn_ptr:
                        health = read_uint32(process_handle, pawn_ptr + m_iHealth)
                        print(f"    Health: {health}")

if __name__ == "__main__":
    main()
