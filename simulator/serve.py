"""Serve only the simulator and SDK preview assets on loopback."""
import argparse
import sys
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit, unquote

parser = argparse.ArgumentParser()
parser.add_argument('--sdk', type=Path, required=True)
parser.add_argument('--out', type=Path, required=True)
parser.add_argument('--port', type=int, default=43222)
args = parser.parse_args()
sdk, out, here = args.sdk.resolve(), args.out.resolve(), Path(__file__).resolve().parent
sys.path.insert(0, str(sdk))
from tooling.preview import preview_bundle
preview = preview_bundle(out / 'preview')  # SDK rejects stale or modified preview inputs.
allowed = {'/': (here / 'index.html', 'text/html'), '/sim/app.mjs': (here / 'app.mjs', 'text/javascript'),
           '/sim/style.css': (here / 'style.css', 'text/css'), '/sim/sim.wasm': (out / 'sim.wasm', 'application/wasm'),
           '/sdk/browser/display.mjs': (sdk / 'sdk/browser/display.mjs', 'text/javascript'),
           '/sdk/browser/controls.mjs': (sdk / 'sdk/browser/controls.mjs', 'text/javascript'),
           '/harness/screen.mjs': (sdk / 'harness/screen.mjs', 'text/javascript')}
class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        path = unquote(urlsplit(self.path).path)
        item = preview.get(path)
        if item:
            mime, data = item
        elif path in allowed:
            source, mime = allowed[path]
            data = source.read_bytes()
        else:
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header('Content-Type', mime)
        self.send_header('Content-Length', str(len(data)))
        self.send_header('Cache-Control', 'no-store')
        self.send_header('X-Content-Type-Options', 'nosniff')
        self.send_header('Content-Security-Policy', "default-src 'self'; script-src 'self' 'wasm-unsafe-eval'; style-src 'self'; connect-src 'self'; object-src 'none'; base-uri 'none'")
        self.end_headers()
        self.wfile.write(data)

class Server(ThreadingHTTPServer):
    allow_reuse_address = False
    def server_bind(self):
        import socket
        if hasattr(socket, 'SO_EXCLUSIVEADDRUSE'):
            self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
        super().server_bind()

server = Server(('127.0.0.1', args.port), Handler)
print(f'Note Practice simulator: http://127.0.0.1:{args.port}/', flush=True)
try:
    server.serve_forever()
except KeyboardInterrupt:
    pass
finally:
    server.server_close()
