import json

print("FireBot laptop gateway (simulado)")

while True:
    line = input(">> ")

    try:
        data = json.loads(line)
        print("Parsed:", data)

        if data.get("alert"):
            print("🔥 ALERTA:", data["node_id"])

    except:
        print("RAW:", line)