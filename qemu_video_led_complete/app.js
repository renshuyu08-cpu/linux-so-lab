// 강의 영상과 동일한 흐름: Express + shelljs + /led?LED=1 또는 0
'use strict';
const express = require('express');
const shell = require('shelljs');
const path = require('path');
const fs = require('fs');
const app = express();
const ROOT = __dirname;

app.use(express.static(path.join(ROOT, 'public')));
app.get('/', function(req, res) {
    res.redirect('/index.html');
});

app.get('/led', function(req, res) {
    const led = req.query.LED;
    if (led !== '1' && led !== '0') {
        return res.status(400).send('LED must be 1 or 0');
    }
    // 영상의 shell.exec('./on') 또는 shell.exec('./off') 대응
    const exe = led === '1' ? './on' : './off';
    const oldDir = shell.pwd().toString();
    shell.cd(ROOT); // QEMU에서 실행 파일이 있는 디렉터리로 이동
    const result = shell.exec(exe, {silent: true});
    shell.cd(oldDir);
    if (result.code !== 0) {
        console.error('[ERROR]', result.stderr || result.stdout);
        return res.status(500).send('<h1>LED command failed</h1><a href="/index.html">Main Page</a>');
    }
    console.log(result.stdout.trim());
    const label = led === '1' ? 'ON' : 'OFF';
    res.send('<!DOCTYPE html><html><head><meta charset="utf-8"><title>LED</title></head><body>' +
             '<h1>LED is ' + label + '!</h1><br><a href="/index.html">Main Page</a>' +
             '</body></html>');
});

app.get('/api/status', function(req, res) {
    let value = '?';
    try { value = fs.readFileSync('/tmp/qemu_video_led.state', 'utf8').trim(); } catch (e) {}
    res.json({led: value === '1' ? 'ON' : value === '0' ? 'OFF' : 'UNKNOWN',
              backend: process.env.LED_BACKEND === 'gpio' ? 'gpio-sim' : 'demo'});
});

app.listen(3000, '0.0.0.0', function() {
    console.log('Express server has started on port 3000');
    console.log('LED_BACKEND=' + (process.env.LED_BACKEND || 'demo'));
});
