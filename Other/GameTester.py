##
## EPITECH PROJECT, 2024
## B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
## File description:
## GameTester.py
##

import subprocess
import time
import os
import random
from pynput.keyboard import Controller, Key

keyboard = Controller()

# ANSI escape codes for colors and bold text
class Colors:
    BOLD = '\033[1m'
    RED = '\033[91m'
    GREEN = '\033[92m'
    YELLOW = '\033[93m'
    BLUE = '\033[94m'
    CYAN = '\033[96m'
    RESET = '\033[0m'

def kill_port(port):
    print(f"{Colors.BOLD}{Colors.YELLOW}Killing process running on port {port}...{Colors.RESET}")
    try:
        process_id = subprocess.check_output(f"lsof -t -i:{port}", shell=True).decode().strip()
        if process_id:
            os.system(f"kill {process_id}")
            print(f"{Colors.BOLD}{Colors.GREEN}Port {port} is now free to use.{Colors.RESET}")
        else:
            print(f"{Colors.BOLD}{Colors.RED}No process found on port {port}.{Colors.RESET}")
    except subprocess.CalledProcessError:
        print(f"{Colors.BOLD}{Colors.RED}No process found on port {port}.{Colors.RESET}")

def run_makefile():
    print(f"{Colors.BOLD}{Colors.BLUE}Running Makefile...{Colors.RESET}")
    subprocess.run(["make"], check=True)

def run_fclean():
    print(f"{Colors.BOLD}{Colors.BLUE}Running fclean...{Colors.RESET}")
    subprocess.run(["make", "fclean"], check=True)

def launch_server():
    print(f"{Colors.BOLD}{Colors.CYAN}Launching server...{Colors.RESET}")
    server_process = subprocess.Popen(["./build/jetpack_server", "-p", "4040", "-m", "Maps/FirstMap.txt"])
    time.sleep(2)
    return server_process

def launch_terminal_with_client(position):
    print(f"{Colors.BOLD}{Colors.CYAN}Launching terminal with client at position {position}...{Colors.RESET}")
    return subprocess.Popen(["xterm", "-geometry", f"80x24+{position[0]}+{position[1]}", "-e", "./build/jetpack_client"])

def move_randomly():
    print(f"{Colors.BOLD}{Colors.YELLOW}Simulating random key presses for arrow keys...{Colors.RESET}")
    for _ in range(10):
        key = random.choice([Key.space])
        print(f"{Colors.BOLD}{Colors.GREEN}Pressing {key}{Colors.RESET}")
        keyboard.press(key)
        time.sleep(0.1)
        keyboard.release(key)
        time.sleep(0.5)

def main():
    try:
        print(f"{Colors.BOLD}{Colors.BLUE}Starting game testing...{Colors.RESET}")
        kill_port(4040)
        print(f"{Colors.BOLD}{Colors.GREEN}Port 4040 is now free to use.{Colors.RESET}")

        run_makefile()

        server_process = launch_server()

        client1_process = launch_terminal_with_client((0, 0))
        time.sleep(1)

        print(f"{Colors.BOLD}{Colors.YELLOW}Focusing on first client...{Colors.RESET}")
        move_randomly()

        client2_process = launch_terminal_with_client((500, 0))
        time.sleep(1)
    
        print(f"{Colors.BOLD}{Colors.YELLOW}Focusing on second client...{Colors.RESET}")
        move_randomly()

        print(f"{Colors.BOLD}{Colors.RED}Quitting first client...{Colors.RESET}")
        client1_process.terminate()
        client1_process.wait()

        print(f"{Colors.BOLD}{Colors.RED}Quitting second client...{Colors.RESET}")
        client2_process.terminate()
        client2_process.wait()

        print(f"{Colors.BOLD}{Colors.RED}Quitting server...{Colors.RESET}")
        server_process.terminate()
        server_process.wait()

        print(f"{Colors.BOLD}{Colors.GREEN}All processes terminated successfully.{Colors.RESET}")

        kill_port(4040)
        print(f"{Colors.BOLD}{Colors.GREEN}Port 4040 is now free.{Colors.RESET}")

        run_fclean()
        print(f"{Colors.BOLD}{Colors.BLUE}Exiting...{Colors.RESET}")

    except Exception as e:
        print(f"{Colors.BOLD}{Colors.RED}An error occurred: {e}{Colors.RESET}")

if __name__ == "__main__":
    main()
