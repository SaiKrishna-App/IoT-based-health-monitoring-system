from flask import Flask, render_template
import requests

app = Flask(__name__)

# ThingSpeak API info
CHANNEL_ID = "3043744"   # Replace with your ThingSpeak Channel ID
READ_API_KEY = "GHCSNMT7DMG5R43O"  # Optional, if channel is private

@app.route("/")
def index():
    url = f"https://api.thingspeak.com/channels/{CHANNEL_ID}/fields/1.json?results=10"
    response = requests.get(url).json()
    
    # Extract temperature values
    temps = [entry["field1"] for entry in response["feeds"] if entry["field1"]]
    
    url2 = f"https://api.thingspeak.com/channels/{CHANNEL_ID}/fields/2.json?results=10"
    response2 = requests.get(url2).json()
    
    # Extract pulse values
    pulses = [entry["field2"] for entry in response2["feeds"] if entry["field2"]]

    return render_template("index.html", temps=temps, pulses=pulses)

if __name__ == "__main__":
    app.run(debug=True)
