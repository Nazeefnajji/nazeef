from selenium import webdriver
from selenium.webdriver.chrome.options import Options
import time
import os

def capture_screenshot():
    # Set up Chrome options
    chrome_options = Options()
    chrome_options.add_argument("--headless")  # Run in headless mode
    chrome_options.add_argument("--no-sandbox")
    chrome_options.add_argument("--disable-dev-shm-usage")
    chrome_options.add_argument("--window-size=1200,800")
    
    # Initialize the driver
    driver = webdriver.Chrome(options=chrome_options)
    
    try:
        # Get the absolute path to the HTML file
        current_dir = os.path.dirname(os.path.abspath(__file__))
        html_path = os.path.join(current_dir, 'ecommerce-frontend.html')
        file_url = f"file:///{html_path.replace(os.sep, '/')}"
        
        # Navigate to the HTML file
        driver.get(file_url)
        
        # Wait for page to load
        time.sleep(3)
        
        # Take screenshot
        driver.save_screenshot("ecommerce-screenshot.png")
        print("Screenshot captured: ecommerce-screenshot.png")
        
    except Exception as e:
        print(f"Error capturing screenshot: {e}")
    
    finally:
        driver.quit()

if __name__ == "__main__":
    capture_screenshot()

