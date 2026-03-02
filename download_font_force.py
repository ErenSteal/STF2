import requests
import os

urls = [
    "https://github.com/kolijok/b1gwarexd/raw/master/csgo_icons.ttf",
    "https://github.com/Foxyy420/foxyy_private/raw/master/CSGOSimple/Resources/csgo_icons.ttf",
    "https://github.com/danielkrupinski/Osiris/raw/master/Osiris/Resources/csgo_icons.ttf",
    "https://github.com/SteamDatabase/GameTracking-CSGO/raw/master/csgo/resource/flash/csgo_icons.ttf",
    "https://raw.githubusercontent.com/rollraw/hvjc/master/csgo_icons.ttf"
]

dest = "C:\\STF2\\csgo_icons.ttf"

for url in urls:
    try:
        print(f"Trying {url}...")
        response = requests.get(url, verify=False, timeout=10)
        if response.status_code == 200:
            with open(dest, "wb") as f:
                f.write(response.content)
            print(f"Success! Downloaded to {dest}")
            # Verify size
            size = os.path.getsize(dest)
            print(f"File size: {size} bytes")
            if size > 1000:
                exit(0)
            else:
                print("File too small, trying next...")
        else:
            print(f"Failed with status {response.status_code}")
    except Exception as e:
        print(f"Error: {e}")

print("All downloads failed.")
exit(1)
