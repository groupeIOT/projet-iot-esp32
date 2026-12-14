import os
import requests
from mcp.server.fastmcp import FastMCP

ESP32_IP = os.environ.get("ESP32_IP", "172.20.10.6")
BASE_URL = f"http://{ESP32_IP}"

mcp = FastMCP("ESP32 Controller")


@mcp.tool()
def list_capabilities() -> str:
    """Decouvre ce que l'ESP32 sait faire : renvoie /info et la liste des routes (/routes).
    A appeler en premier pour savoir quelle route utiliser."""
    try:
        info = requests.get(f"{BASE_URL}/info", timeout=5).text
        routes = requests.get(f"{BASE_URL}/routes", timeout=5).text
        return "Infos : " + info + "\nRoutes disponibles : " + routes
    except requests.RequestException as e:
        return f"Erreur de communication avec l'ESP32 : {e}"


@mcp.tool()
def execute_command(route: str) -> str:
    """Appelle une route de l'ESP32 parmi celles donnees par list_capabilities.
    Exemples : /led?state=on, /led?state=off, /led, /distance."""
    route = route.strip()
    if not route.startswith("/"):
        route = "/" + route

    try:
        response = requests.get(BASE_URL + route, timeout=5)
        response.raise_for_status()
        return response.text
    except requests.RequestException as e:
        return f"Erreur de communication avec l'ESP32 : {e}"


if __name__ == "__main__":
    mcp.run()
