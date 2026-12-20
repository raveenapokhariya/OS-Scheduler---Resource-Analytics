import json, os, subprocess
from pathlib import Path
from flask import Flask, request, jsonify, send_from_directory

ROOT = Path(__file__).resolve().parent.parent
ENGINE = ROOT / "web" / ("engine.exe" if os.name == "nt" else "engine")
SOURCES = [ROOT / "osmodule" / f for f in ("api.cpp", "scheduler.cpp")]
ALGOS = ["FCFS", "SJF", "SRTF", "Priority", "Round Robin"]
app = Flask(__name__, static_folder="static")

def build_engine():
    if not ENGINE.exists() or ENGINE.stat().st_mtime < max(s.stat().st_mtime for s in SOURCES):
        subprocess.run(["g++", "-std=c++17", "-O2", *map(str, SOURCES), "-o", str(ENGINE)], check=True)

def connect():
    import mysql.connector

    password = os.getenv("MYSQL_PASSWORD", "")

    print("DEBUG: Password available:", bool(password))

    try:
        db = mysql.connector.connect(
            host="127.0.0.1",
            port=3306,
            user="root",
            password=password,
            database="os_analytics",
            connection_timeout=5
        )

        print("DEBUG: Flask MySQL connection successful!")
        return db

    except Exception as e:
        print("DEBUG: MySQL connection error:", repr(e))
        raise

def simulate(algo, quantum, procs):
    text = f"{algo.replace(' ', '')} {quantum} {len(procs)}\n" + "".join(f"{a} {b} {c}\n" for a, b, c in procs)
    out = subprocess.run([str(ENGINE)], input=text, capture_output=True, text=True, timeout=10, check=True)
    r = json.loads(out.stdout)
    p, t = r["processes"], r["timeline"]
    n, end = len(p), max(x["ct"] for x in p)
    busy = sum(x["bt"] for x in p)
    r["algorithm"] = algo
    r["metrics"] = {"avg_waiting": sum(x["wt"] for x in p) / n,
        "avg_turnaround": sum(x["tat"] for x in p) / n, "avg_response": sum(x["rt"] for x in p) / n,
        "cpu_utilization": 100 * busy / end, "throughput": n / end, "idle_time": end - busy,
        "context_switches": sum(a["pid"] != b["pid"] for a, b in zip(t, t[1:]))}
    return r

def save(r, quantum):
    m, p = r["metrics"], r["processes"]
    try:
        db = connect()
        try:
            c = db.cursor()
            c.execute("INSERT INTO scheduling_runs (algorithm,time_quantum,process_count,avg_waiting_time,"
                "avg_turnaround_time,avg_response_time,cpu_utilization,throughput,context_switches) "
                "VALUES (%s,%s,%s,%s,%s,%s,%s,%s,%s)",
                (r["algorithm"], quantum if r["algorithm"] == "Round Robin" else None, len(p),
                 m["avg_waiting"], m["avg_turnaround"], m["avg_response"], m["cpu_utilization"],
                 m["throughput"], m["context_switches"]))
            run = c.lastrowid
            c.executemany("INSERT INTO processes (run_id,pid,arrival_time,burst_time,priority) VALUES (%s,%s,%s,%s,%s)",
                [(run, x["pid"], x["at"], x["bt"], x["priority"]) for x in p])
            c.executemany("INSERT INTO scheduling_results (run_id,pid,completion_time,turnaround_time,waiting_time,response_time) "
                "VALUES (%s,%s,%s,%s,%s,%s)", [(run, x["pid"], x["ct"], x["tat"], x["wt"], x["rt"]) for x in p])
            db.commit()
            return run
        finally:
            db.close()
    except Exception as e:
        print("Database not saved:", e)

def read_input():
    d = request.get_json(silent=True) or {}
    try:
        q = int(d.get("quantum", 2))
        procs = [(int(x["at"]), int(x["bt"]), int(x["priority"])) for x in d["processes"]]
    except (KeyError, TypeError, ValueError):
        return None
    ok = 1 <= len(procs) <= 100 and 1 <= q <= 10000 and all(
        0 <= a <= 10000 and 1 <= b <= 10000 and 0 <= c <= 10000 for a, b, c in procs)
    return (d, q, procs) if ok else None

BAD = {"error": "Use 1-100 processes, whole numbers up to 10000, burst and quantum at least 1."}

@app.get("/")
def home():
    return send_from_directory(app.static_folder, "index.html")

@app.post("/api/run")
def run():
    i = read_input()
    if not i or i[0].get("algorithm") not in ALGOS:
        return jsonify(BAD), 400
    r = simulate(i[0]["algorithm"], i[1], i[2])
    r["run_id"] = save(r, i[1])
    return jsonify(r)

@app.post("/api/compare")
def compare():
    i = read_input()
    if not i:
        return jsonify(BAD), 400
    return jsonify([simulate(a, i[1], i[2]) for a in ALGOS])

@app.get("/api/history")
def history():
    try:
        db = connect()
        try:
            c = db.cursor(dictionary=True)
            c.execute("SELECT run_id,algorithm,process_count,avg_waiting_time,cpu_utilization "
                      "FROM scheduling_runs ORDER BY run_id DESC LIMIT 10")
            return jsonify(c.fetchall())
        finally:
            db.close()
    except Exception:
        return jsonify({"error": "MySQL is not connected"}), 503

build_engine()
if __name__ == "__main__":
    app.run(port=5000)
