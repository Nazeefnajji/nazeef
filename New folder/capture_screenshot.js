const puppeteer = require('puppeteer');

async function captureScreenshot() {
    const browser = await puppeteer.launch();
    const page = await browser.newPage();
    
    // Set viewport size
    await page.setViewport({ width: 1200, height: 800 });
    
    // Navigate to the local HTML file
    await page.goto('file://' + __dirname + '/ecommerce-frontend.html', {
        waitUntil: 'networkidle0'
    });
    
    // Wait a bit for any animations to complete
    await page.waitForTimeout(2000);
    
    // Take screenshot
    await page.screenshot({
        path: 'ecommerce-screenshot.png',
        fullPage: true,
        quality: 90
    });
    
    await browser.close();
    console.log('Screenshot captured: ecommerce-screenshot.png');
}

captureScreenshot().catch(console.error);

