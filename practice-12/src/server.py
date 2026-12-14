#!/usr/bin/env python3
"""Loopback-only demonstration of the registration API for practice 12."""

import argparse
import json
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import unquote, urlsplit


COLLECTION = "/register/user"
FIELDS = ("login", "fio", "gender", "passport", "birthday", "phoneNumber", "email")


class RegistrationServer(HTTPServer):
    def __init__(self, port):
        super().__init__(("127.0.0.1", port), RegistrationHandler)
        self.records = {}


class RegistrationHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        path = urlsplit(self.path).path
        if path in (COLLECTION, COLLECTION + "/"):
            self.reply(HTTPStatus.OK, list(self.server.records.values()))
            return

        login = self.login_from_path(path)
        if login not in self.server.records:
            self.reply(HTTPStatus.NOT_FOUND, {"error": "Registration not found"})
            return
        self.reply(HTTPStatus.OK, self.server.records[login])

    def do_POST(self):
        self.save_registration(create=True)

    def do_PUT(self):
        self.save_registration(create=False)

    def do_DELETE(self):
        login = self.login_from_path(urlsplit(self.path).path)
        if login not in self.server.records:
            self.reply(HTTPStatus.NOT_FOUND, {"error": "Registration not found"})
            return
        del self.server.records[login]
        self.reply(HTTPStatus.NO_CONTENT)

    def save_registration(self, create):
        if urlsplit(self.path).path != COLLECTION + "/":
            self.reply(HTTPStatus.NOT_FOUND, {"error": "Route not found"})
            return
        if self.headers.get_content_type() != "application/json":
            self.reply(HTTPStatus.UNSUPPORTED_MEDIA_TYPE, {"error": "Expected application/json"})
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if not 0 < length <= 65536:
                raise ValueError("Invalid Content-Length")
            record = json.loads(self.rfile.read(length).decode("utf-8"))
            if not isinstance(record, dict) or any(
                not isinstance(record.get(field), str) for field in FIELDS
            ):
                raise ValueError("Expected text in all registration fields")
            login = record["login"]
            if not login.strip() or login in (".", "..") or record["gender"] not in ("male", "female"):
                raise ValueError("Invalid login or gender")
        except ValueError as error:
            self.reply(HTTPStatus.BAD_REQUEST, {"error": str(error)})
            return

        exists = login in self.server.records
        if create and exists:
            self.reply(HTTPStatus.CONFLICT, {"error": "Registration already exists"})
            return
        if not create and not exists:
            self.reply(HTTPStatus.NOT_FOUND, {"error": "Registration not found"})
            return

        self.server.records[login] = {field: record[field] for field in FIELDS}
        self.reply(HTTPStatus.CREATED if create else HTTPStatus.OK, self.server.records[login])

    @staticmethod
    def login_from_path(path):
        prefix = COLLECTION + "/"
        if path.startswith(prefix):
            segment = path[len(prefix):]
            if segment and "/" not in segment:
                return unquote(segment)
        return None

    def reply(self, status, data=None):
        self.send_response(status)
        if data is None:
            self.end_headers()
            return
        body = json.dumps(data, ensure_ascii=False).encode("utf-8")
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, format_string, *args):
        pass


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8080, help="Local port (default: 8080)")
    args = parser.parse_args()
    with RegistrationServer(args.port) as server:
        print(f"http://127.0.0.1:{server.server_port}", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
