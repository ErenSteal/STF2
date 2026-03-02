import urllib.request
import json
import ssl

def inspect_buttons():
    ctx = ssl.create_default_context()
    ctx.check_hostname = False
    ctx.verify_mode = ssl.CERT_NONE

    url = "https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/buttons.json"
    print(f"Fetching {url}...")
    
    try:
        with urllib.request.urlopen(url, context=ctx) as response:
            content = response.read().decode()
            print(f"Content length: {len(content)}")
            data = json.loads(content)
            
            if "client.dll" in data:
                client = data["client.dll"]
                print(f"Buttons count: {len(client)}")
                for k in client.keys():
                    print(f"{k}: {hex(client[k])}")
            else:
                print("client.dll not found in buttons.json")
                
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    inspect_buttons()
