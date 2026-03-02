import urllib.request
import json
import ssl
import sys

def inspect():
    ctx = ssl.create_default_context()
    ctx.check_hostname = False
    ctx.verify_mode = ssl.CERT_NONE

    url = "https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/offsets.json"
    print(f"Fetching {url}...")
    
    try:
        with urllib.request.urlopen(url, context=ctx) as response:
            content = response.read().decode()
            print(f"Content length: {len(content)}")
            data = json.loads(content)
            print(f"Top keys: {list(data.keys())}")
            
            if "client.dll" in data:
                client = data["client.dll"]
                print(f"Client keys count: {len(client)}")
                found = False
                for k in client.keys():
                    if "dw" in k or "force" in k.lower():
                        print(f"{k}: {hex(client[k])}")
                        found = True
                if not found:
                    print("No 'dw' or 'force' keys found in client.dll")
            else:
                print("client.dll not found in JSON")
                
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    inspect()
