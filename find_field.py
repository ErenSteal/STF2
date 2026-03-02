import urllib.request, json, ssl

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
        return {}

client = get_json('https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/client_dll.json')

if not client:
    print("Failed.")
    exit(1)

print('--- Searching for "Index" in C_CSPlayerPawn and C_CSPlayerPawnBase ---')
classes = ['C_CSPlayerPawn', 'C_CSPlayerPawnBase']
for cls in classes:
    if cls in client['client.dll']['classes']:
        print(f'\nFields for {cls}:')
        for field, offset in client['client.dll']['classes'][cls]['fields'].items():
            if 'Index' in field:
                print(f'{cls}::{field} = {offset:#x}')
