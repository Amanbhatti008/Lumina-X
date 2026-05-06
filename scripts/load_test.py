import requests
import json
import time
import random
import concurrent.futures

BASE_URL = "http://localhost:8080"

def place_order(user_id):
    order = {
        "user_id": user_id,
        "price": round(random.uniform(42000, 42100), 2),
        "quantity": round(random.uniform(0.01, 0.5), 4),
        "side": random.randint(0, 1)
    }
    try:
        start_time = time.perf_counter()
        response = requests.post(f"{BASE_URL}/api/order", json=order)
        end_time = time.perf_counter()
        
        latency_ms = (end_time - start_time) * 1000
        return response.status_code, latency_ms
    except Exception as e:
        return 500, 0

def run_load_test(num_orders=1000, workers=10):
    print(f"🚀 Starting Load Test: {num_orders} orders with {workers} workers...")
    
    latencies = []
    success_count = 0
    
    start_test = time.perf_counter()
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as executor:
        futures = [executor.submit(place_order, f"user_{i%5}") for i in range(num_orders)]
        for future in concurrent.futures.as_completed(futures):
            status, latency = future.result()
            if status == 200:
                success_count += 1
                latencies.append(latency)
    
    end_test = time.perf_counter()
    
    duration = end_test - start_test
    avg_latency = sum(latencies) / len(latencies) if latencies else 0
    tps = success_count / duration
    
    print("\n📊 Load Test Results:")
    print(f"Total Time: {duration:.2f}s")
    print(f"Success Rate: {success_count}/{num_orders}")
    print(f"Throughput: {tps:.2f} orders/sec")
    print(f"Avg Latency: {avg_latency:.2f}ms")

if __name__ == "__main__":
    run_load_test()
