#!/usr/bin/env node
// Automated UI Verification & Viewport Check for Stoneridge Vibreit v2.0.0
import http from 'node:http';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const UI_DIR = path.resolve(__dirname, '../ui');

const MIME = {
  '.html': 'text/html; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.js': 'application/javascript; charset=utf-8',
  '.wasm': 'application/wasm',
  '.svg': 'image/svg+xml'
};

function startServer() {
  const srv = http.createServer((req, res) => {
    const cleanUrl = (req.url || '/').split('?')[0];
    const rel = cleanUrl === '/' ? 'index.html' : cleanUrl.replace(/^\/+/, '');
    const filePath = path.join(UI_DIR, rel);
    if (!fs.existsSync(filePath) || fs.statSync(filePath).isDirectory()) {
      res.writeHead(404);
      res.end('Not found');
      return;
    }
    const ext = path.extname(filePath);
    res.writeHead(200, { 'Content-Type': MIME[ext] || 'application/octet-stream' });
    fs.createReadStream(filePath).pipe(res);
  });
  return new Promise((resolve) => srv.listen(0, '127.0.0.1', () => resolve(srv)));
}

async function run() {
  const { chromium } = await import('playwright');
  const srv = await startServer();
  const port = srv.address().port;
  const browser = await chromium.launch({ headless: true });

  const errors = [];
  try {
    for (const vp of [{ width: 1280, height: 800 }, { width: 960, height: 620 }, { width: 1920, height: 1200 }]) {
      const page = await browser.newPage({ viewport: vp });
      page.on('pageerror', (e) => errors.push(`PageError @ ${vp.width}x${vp.height}: ${e.message}`));
      page.on('console', (msg) => {
        if (msg.type() === 'error') errors.push(`ConsoleError @ ${vp.width}x${vp.height}: ${msg.text()}`);
      });

      await page.goto(`http://127.0.0.1:${port}/index.html`, { waitUntil: 'networkidle' });
      await page.waitForSelector('.space-card.active');

      // Verify ECO button visual feedback (ECO: ON + data-eco="true" + visible badge)
      await page.click('#ecoBtn');
      const ecoAttr = await page.getAttribute('html', 'data-eco');
      const ecoText = await page.textContent('#ecoBtnLabel');
      if (ecoAttr !== 'true' || ecoText !== 'ECO: ON') {
        throw new Error(`ECO toggle failed: attr=${ecoAttr} text=${ecoText}`);
      }
      await page.click('#ecoBtn');

      // Exercise tabs, OLED modes, bottom shaper buttons, theme toggle
      for (const tab of ['tone', 'spatial', 'perform', 'space']) {
        await page.click(`.insp-tab-btn[data-tab="${tab}"]`);
      }
      for (const view of ['stage', 'groove', 't60']) {
        await page.click(`.oled-tab-btn[data-view="${view}"]`);
      }
      const shaperCount = await page.locator('#shaperBottomBar .shaper-mode-btn').count();
      if (shaperCount !== 5) throw new Error(`Expected 5 bottom shaper buttons, got ${shaperCount}`);

      await page.click('#themeBtn');
      const theme = await page.getAttribute('html', 'data-theme');
      if (theme !== 'obsidian') throw new Error(`Expected obsidian theme, got ${theme}`);
      await page.click('#themeBtn');

      // Verify Preset Browser select & click-again deselect
      await page.click('#presetOpenBtn');
      await page.waitForSelector('#browserModal', { state: 'visible' });
      const count = await page.locator('#presetGrid .preset-item').count();
      if (count !== 165) throw new Error(`Expected 165 presets in browser, got ${count}`);

      // Click preset 1 to select, then click preset 1 again to deselect
      await page.locator('#presetGrid .preset-item').nth(1).click();
      const activeAfterSelect = await page.locator('#presetGrid .preset-item.active').count();
      if (activeAfterSelect !== 1) throw new Error('Expected 1 active preset after selecting');
      await page.locator('#presetGrid .preset-item').nth(1).click();
      const activeAfterDeselect = await page.locator('#presetGrid .preset-item.active').count();
      if (activeAfterDeselect !== 0) throw new Error('Expected 0 active presets after clicking again to deselect');

      await page.click('#browserCloseBtn');
      await page.close();
    }
  } finally {
    await browser.close();
    srv.close();
  }

  if (errors.length) {
    console.error(errors.join('\n'));
    process.exit(1);
  }
  console.log('UI AUDIT PASS: 165 presets, 3 viewports, ECO visual feedback, preset toggle-deselect, 5 shaper buttons, 0 errors.');
}

run().catch((e) => {
  console.error(e);
  process.exit(1);
});
