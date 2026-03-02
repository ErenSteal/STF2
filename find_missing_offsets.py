import json
import urllib.request
import ssl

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

fields_to_find = [
    'm_flFlashBangTime',
    'm_flFlashDuration',
    'm_flFlashMaxAlpha',
    'm_bSpotted',
    'm_bSpottedByMask',
    'm_vecViewOffset',
    'm_modelState',
    'm_boneArray',
    'm_pGameSceneNode',
    'm_iTeamNum',
    'm_iHealth',
    'm_hPlayerPawn',
    'm_vecAbsOrigin'
]

print("Searching for fields...")

if 'client.dll' in client:
    for class_name, class_data in client['client.dll']['classes'].items():
        for field, offset in class_data['fields'].items():
            for target in fields_to_find:
                if target == field:
                    print(f"{class_name}::{field} = {offset:#x}")

