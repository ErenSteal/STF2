import urllib.request
import json
import ssl

# Bypass SSL verification
ctx = ssl.create_default_context()
ctx.check_hostname = False
ctx.verify_mode = ssl.CERT_NONE

def get_json(url):
    try:
        req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
        with urllib.request.urlopen(req, context=ctx) as response:
            return json.loads(response.read().decode())
    except Exception as e:
        print(f"Error fetching {url}: {e}")
        return None

client_data = get_json('https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/client_dll.json')

if not client_data:
    print("Failed to fetch data")
    exit(1)

def search_field(field_name):
    print(f"\nSearching for {field_name}...")
    found = False
    for cls_name, cls_data in client_data['client.dll']['classes'].items():
        if field_name in cls_data['fields']:
            print(f"Found in {cls_name}: {cls_data['fields'][field_name]:#x}")
            found = True
    if not found:
        print("Not found.")

search_field("m_iIDEntIndex")
search_field("m_AttributeManager")
