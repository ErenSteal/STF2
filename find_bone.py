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

print('--- Searching for "bone" ---')
classes = client['client.dll']['classes']
for cls_name, cls_data in classes.items():
    for field, offset in cls_data['fields'].items():
        if 'bone' in field.lower():
            print(f'{cls_name}::{field} = {offset:#x}')
