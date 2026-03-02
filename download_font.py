import urllib.request
import os
import time

def verify_ttf(path):
    try:
        if os.path.getsize(path) < 1000:
            return False
        with open(path, "rb") as f:
            header = f.read(4)
            # TTF header: 00 01 00 00
            if header == b'\x00\x01\x00\x00':
                return True
    except:
        pass
    return False

def download_file(url, path):
    try:
        print(f"Trying {url}...")
        req = urllib.request.Request(
            url, 
            headers={
                'User-Agent': 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36',
                'Accept': '*/*'
            }
        )
        with urllib.request.urlopen(req, timeout=15) as response:
            if response.getcode() == 200:
                content = response.read()
                with open(path, "wb") as f:
                    f.write(content)
                if verify_ttf(path):
                    print(f"[SUCCESS] Downloaded valid TTF from {url}")
                    return True
                else:
                    print(f"[FAIL] Downloaded file is not a valid TTF (Signature mismatch or too small)")
                    try:
                        os.remove(path)
                    except:
                        pass
            else:
                print(f"[FAIL] Status code: {response.getcode()}")
    except Exception as e:
        print(f"[FAIL] Error: {e}")
    return False

urls = [
    "https://github.com/atiksoftware/csgo_memory_hacking_examples/raw/master/csgo_fonts/csgo_icons.ttf",
    "https://github.com/Foxyy420/foxyy_private/raw/master/CSGOSimple/Resources/csgo_icons.ttf",
    "https://github.com/kolijok/b1gwarexd/raw/master/csgo_icons.ttf",
    "https://github.com/danielkrupinski/Osiris/raw/master/Osiris/Resources/csgo_icons.ttf",
    "https://github.com/SteamDatabase/GameTracking-CSGO/raw/master/csgo/resource/flash/csgo_icons.ttf",
    "https://raw.githubusercontent.com/rollraw/hvjc/master/csgo_icons.ttf"
]

target_path = "csgo_icons.ttf"

if os.path.exists(target_path):
    if verify_ttf(target_path):
        print("csgo_icons.ttf already exists and is valid.")
        exit(0)
    else:
        print("csgo_icons.ttf exists but is invalid. Redownloading...")

success = False
for url in urls:
    if download_file(url, target_path):
        success = True
        break

if not success:
    print("All download attempts failed.")
    print("Please manually download csgo_icons.ttf and place it in this directory.")
    exit(1)
