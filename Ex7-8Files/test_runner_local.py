import subprocess
import json
import os
import select
import threading
import queue
import sys

# === Possible result codes ===
LEGAL_MOVE = 0
CHECK = 1
MATE = 2
DRAW = 3
SELF_CHECK = 4
INVALID_INDEX = 5
ILLEGAL_MOVE = 6
CAPTURE = 12
CAPTURE_CHECK = 13
CAPTURE_MATE = 41
CAPTURE_DRAW = 42

test_data = {
    "Kasparov": [
        ["e2e4", 0], ["d6d5", 2], ["e7e5", 0], ["e4e5", 6], ["e4f5", 6], ["e4d5", 6],
        ["b1d2", 3], ["b1c3", 0], ["g8f6", 0], ["c3b4", 6], ["c3c4", 6], ["c3d4", 6], ["c3c6", 6],
        ["g1f3", 0], ["b8c6", 0], ["f1b5", 0], ["f8b4", 0], ["b5d5", 6], ["b5b6", 6], ["b5a5", 6],
        ["b5c6", 0], ["b4c3", 0], ["d2d3", 4], ["d2c3", 0], ["b7c6", 0], ["f4f3", 2], ["f3e5", 0],
        ["e4f6", 2], ["f6e4", 0], ["d1f3", 0], ["e4c5", 0], ["f3f2", 3], ["f3g2", 3], ["e1e2", 0],
        ["c3e2", 2], ["a7a5", 0], ["e2e4", 6], ["e2c4", 6], ["e2d3", 4], ["h1d1", 0], ["a8b7", 6],
        ["a8b6", 6], ["a8a6", 0], ["f3f7", 1]
    ],
    "Scholars mate": [
        ["e2e4", 0], ["e7e5", 0], ["d1h5", 0], ["b8c6", 0], ["f1c4", 0], ["g8f6", 0], ["h5f7", 1]
    ],
    "Random moves": [
        ["g2g4", 0], ["h7h5", 0], ["g4g6", 6], ["g4h5", 0], ["h8h6", 0], ["e2e5", 6], ["e2e3", 0],
        ["h6e6", 0], ["h5h6", 0], ["e6c4", 6], ["e6c6", 0], ["h6h7", 0], ["c6c3", 0], ["h7h8", 0],
        ["h8h3", 2], ["d7d5", 0]
    ]
}

def printMagtestError(ErrorCode:int):

    #result = subprocess.run(["printMessage",f"{ErrorCode}"], capture_output=True, text=True)
    #print(result.stderr)
    pass
    
# === Utilities ===

def validate_response(move: str, response: str, expected_code: int) -> bool:
    """Validate the response code against the expected code."""
    try:
        response_code = int(response)
        if response_code != expected_code:
            print(f"[FAIL] Move: {move} | Expected: {expected_code}, Got: {response_code}")
            return False
        else:
            print(f"[ OK ] Move: {move} | Code: {response_code}")
            return True
    except ValueError:
        print(f"[ERROR] Invalid response for move {move}: '{response}'")
        printMagtestError(7807)
        return False

# === Process Management ===

def start_process(exe_path: str):
    """Start the chess executable process."""
    return subprocess.Popen(
        [exe_path],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True
    )

def close_process(proc):
    """Close process and report stderr."""
    proc.stdin.close()
    proc.terminate()
    stderr_output = proc.stderr.read()
    if stderr_output:
        print(f"[STDERR] {stderr_output.strip()}")

# === Testing Logic ===

def run_test_case(move_Set: list, proc) -> tuple[int, int]:
    """Run a single test case and return (successes, failures)."""
    successes = 0
    failures = 0
    timeout_sec = 3

    output_queue = queue.Queue()

    # Background thread to read lines from stdout
    def read_output(stdout, q):
        for line in iter(stdout.readline, ''):
            q.put(line)

    thread = threading.Thread(target=read_output, args=(proc.stdout, output_queue), daemon=True)
    thread.start() 

    for move, expected_code in move_Set:
        try:
            proc.stdin.write(move + "\n")
            proc.stdin.flush()
            try:
                # Wait for a response with timeout
                response = output_queue.get(timeout=timeout_sec).strip()
            except queue.Empty:
                printMagtestError(7804)
                raise TimeoutError(f"[ERROR] No response from process after {timeout_sec} seconds for move '{move}'")

            if not response:
                printMagtestError(7805)
                raise RuntimeError(f"[ERROR] Empty response received for move '{move}'")


            if validate_response(move, response, expected_code):
                successes += 1
            else:
                failures += 1
        except Exception as e:
            print(f"[ERROR] Exception during move '{move}': {e}")
            printMagtestError(7806)
            raise

    return successes, failures

def test_chess(move_Set: list, exe_path: str, test_case_name: str) -> float:
    """Run the chess test sequence on the executable and return success rate."""
    print(f"\n=== Running test: {test_case_name} ===")
    try:
        proc = start_process(exe_path)
        successes, failures = run_test_case(move_Set, proc)
        close_process(proc)
    except Exception as e:
        print(f"[ERROR] Failed to run test '{test_case_name}': {e}")
        printMagtestError(7808)
        return 0.0

    total = successes + failures
    success_rate = (successes / total) * 100 if total > 0 else 0.0
    print(f"=== Test '{test_case_name}' completed: {successes} success(es), {failures} failure(s) out of {total} moves ===")
    print(f"=== Success rate for '{test_case_name}': {success_rate:.2f}% ===")
    return success_rate

# === Main ===

def run_chess_test():
    print("=== Chess Testing Framework ===")
    
    candidates = [f for f in os.listdir(".") if f.lower().endswith(".exe")]
    
    if not candidates:
        print("[ERROR] No .exe file found in the current directory.")
        printMagtestError(7801)
        sys.exit(1)
        return 
    elif len(candidates) > 1:
        print("[ERROR] Multiple .exe files found. Please leave only one.")
        print("Found:", candidates)
        printMagtestError(7802)
        sys.exit(1)
        return
    exe_path = os.path.abspath(candidates[0])
    print(f"Using executable: {exe_path}")

    if not test_data:
        print("[ERROR] No Test Data was found.")
        sys.exit(1)
        return

    test_results = []
   

    for test_case_name, move_Set in test_data.items():
        test_score = test_chess(move_Set, exe_path, test_case_name)
        
        test_results.append((test_case_name,test_score))

    if test_results:     
        
        print(f"\n=== summery: ===")
        for res in test_results:
            print(f"({res[0]}: {res[1]:.2f})")
        sys.exit(0)
        
    else:
        printMagtestError(7803)
        print("No tests were run.")
        sys.exit(1)

if __name__ == "__main__":
    run_chess_test()
