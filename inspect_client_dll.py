import urllib.request
import json
import ssl

def inspect_client():
    ctx = ssl.create_default_context()
    ctx.check_hostname = False
    ctx.verify_mode = ssl.CERT_NONE

    url = "https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/client_dll.json"
    print(f"Fetching {url}...")
    
    try:
        with urllib.request.urlopen(url, context=ctx) as response:
            content = response.read().decode()
            data = json.loads(content)
            
            # Check C_EconEntity
            if "client.dll" in data:
                classes = data["client.dll"]["classes"]
                
                if "C_EconEntity" in classes:
                    print("\nC_EconEntity fields:")
                    fields = classes["C_EconEntity"]["fields"]
                    if "m_AttributeManager" in fields:
                        print(f"m_AttributeManager: {hex(fields['m_AttributeManager'])}")
                    else:
                        print("m_AttributeManager NOT found")
                
                if "C_AttributeContainer" in classes:
                    print("\nC_AttributeContainer fields:")
                    fields = classes["C_AttributeContainer"]["fields"]
                    if "m_Item" in fields:
                        print(f"m_Item: {hex(fields['m_Item'])}")
                    else:
                        print("m_Item NOT found")

                if "C_EconItemView" in classes:
                    print("\nC_EconItemView fields:")
                    fields = classes["C_EconItemView"]["fields"]
                    if "m_iItemDefinitionIndex" in fields:
                        print(f"m_iItemDefinitionIndex: {hex(fields['m_iItemDefinitionIndex'])}")
                    else:
                        print("m_iItemDefinitionIndex NOT found")

    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    inspect_client()
