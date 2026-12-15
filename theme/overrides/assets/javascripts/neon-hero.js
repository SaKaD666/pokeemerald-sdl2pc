import * as THREE from "three";
import { EffectComposer } from "three/addons/postprocessing/EffectComposer.js";
import { RenderPass } from "three/addons/postprocessing/RenderPass.js";
import { UnrealBloomPass } from "three/addons/postprocessing/UnrealBloomPass.js";
import { OutputPass } from "three/addons/postprocessing/OutputPass.js";

const SCHEMES = {
  slate: {
    name: "slate",
    background: 0x000000,
    bloom: true,
    lineColor: 0x22ff78,
    whiteColor: 0xffffff,
    auraColor: 0x00ff66,
    auraOpacity: 0.13,
    lineIntensity: 0.46,
    yellowLineIntensity: 0.62,
    whiteLineIntensity: 0.56,
    redLineIntensity: 0.88,
    particleColors: [0x22ff78, 0x22ff78, 0x22ff78, 0xffd700, 0xff243c],
    particleOpacity: 0.65,
  },
  default: {
    name: "default",
    background: 0xfafafa,
    bloom: false,
    lineColor: 0x0b7a3e,
    whiteColor: 0x262626,
    auraColor: 0x0b9944,
    auraOpacity: 0.08,
    lineIntensity: 1.0,
    yellowLineIntensity: 1.0,
    whiteLineIntensity: 1.0,
    redLineIntensity: 1.0,
    particleColors: [0x0b9944, 0x0b9944, 0x077033, 0xa67400, 0xcc162c],
    particleOpacity: 0.4,
  },
};

function currentScheme() {
  return document.body.getAttribute("data-md-color-scheme") === "slate"
    ? SCHEMES.slate
    : SCHEMES.default;
}

function easeOutCubic(t) {
  const c = Math.max(0, Math.min(1, t));
  return 1 - Math.pow(1 - c, 3);
}

function parseColorValue(raw) {
  if (!raw) return null;
  const val = String(raw).trim().toLowerCase();
  if (!val || val === "none" || val === "transparent" || val === "rgba(0, 0, 0, 0)") {
    return null;
  }
  try {
    return new THREE.Color(val);
  } catch {
    return null;
  }
}

function isNearWhite(c) {
  return c.r > 0.92 && c.g > 0.92 && c.b > 0.92;
}

function isNearBlack(c) {
  return c.r < 0.08 && c.g < 0.08 && c.b < 0.08;
}

function isRedDominant(c) {
  return c.r > 0.55 && c.g < 0.35 && c.b < 0.35;
}

function isYellowDominant(c) {
  return c.r > 0.6 && c.g > 0.55 && c.b < 0.35;
}

function isGreenDominant(c) {
  return c.g > 0.5 && c.r < 0.4;
}

function getColorRenderOrder(baseColor, isWhite, useSchemeColor) {
  if (useSchemeColor || isGreenDominant(baseColor)) return 1;
  if (isRedDominant(baseColor)) return 4;
  if (isWhite) return 3;
  return 2;
}

function getIntroTiming(baseColor, isWhite, useSchemeColor, idx) {
  if (isRedDominant(baseColor)) {
    return { start: 0.95, duration: 0.6 };
  }
  if (isYellowDominant(baseColor)) {
    return { start: 0.62, duration: 0.65 };
  }
  if (isWhite) {
    return { start: 0.42, duration: 0.65 };
  }
  return { start: (idx % 6) * 0.04, duration: 1.0 };
}

function extractElementColor(el) {
  const computed = window.getComputedStyle(el);
  if (
    computed.display === "none" ||
    computed.visibility === "hidden" ||
    parseFloat(computed.opacity) === 0
  ) {
    return { skip: true };
  }

  const strokeWidth = parseFloat(computed.strokeWidth);
  const strokeVisible =
    (Number.isNaN(strokeWidth) || strokeWidth > 0) &&
    parseFloat(computed.strokeOpacity) !== 0;
  const fillVisible = parseFloat(computed.fillOpacity) !== 0;

  const strokeColor = strokeVisible
    ? parseColorValue(computed.stroke) || parseColorValue(el.getAttribute("stroke"))
    : null;
  const fillColor = fillVisible
    ? parseColorValue(computed.fill) || parseColorValue(el.getAttribute("fill"))
    : null;

  const color = strokeColor || fillColor;
  if (!color) return { skip: true };

  return {
    skip: false,
    color,
    isWhite: isNearWhite(color),
    useSchemeColor: isNearBlack(color),
  };
}

function applyMatrix(pt, matrix) {
  if (!matrix) return { x: pt.x, y: pt.y };
  return {
    x: matrix.a * pt.x + matrix.c * pt.y + matrix.e,
    y: matrix.b * pt.x + matrix.d * pt.y + matrix.f,
  };
}

function getSvgViewBox(svgEl) {
  const vb = svgEl.viewBox?.baseVal;
  if (vb && vb.width > 0 && vb.height > 0) {
    return { x: vb.x, y: vb.y, width: vb.width, height: vb.height };
  }
  const w = parseFloat(svgEl.getAttribute("width"));
  const h = parseFloat(svgEl.getAttribute("height"));
  if (w > 0 && h > 0) return { x: 0, y: 0, width: w, height: h };
  return null;
}

function isFullCanvasBox(pts, vb) {
  if (!vb || pts.length < 4) return false;
  let minX = Infinity,
    maxX = -Infinity,
    minY = Infinity,
    maxY = -Infinity;
  for (const p of pts) {
    if (p.x < minX) minX = p.x;
    if (p.x > maxX) maxX = p.x;
    if (p.y < minY) minY = p.y;
    if (p.y > maxY) maxY = p.y;
  }
  const w = maxX - minX;
  const h = maxY - minY;
  if (w < vb.width * 0.94 || h < vb.height * 0.94) return false;

  const tol = Math.max(w, h) * 0.02;
  for (const p of pts) {
    const onX = Math.abs(p.x - minX) <= tol || Math.abs(p.x - maxX) <= tol;
    const onY = Math.abs(p.y - minY) <= tol || Math.abs(p.y - maxY) <= tol;
    if (!onX && !onY) return false;
  }
  return true;
}

function sampleSvgSubpaths(svgText) {
  const doc = new DOMParser().parseFromString(svgText, "image/svg+xml");
  const svgEl = doc.querySelector("svg");
  if (!svgEl) return [];

  const host = document.createElement("div");
  host.style.cssText =
    "position:fixed;left:-99999px;top:-99999px;width:1024px;height:1024px;opacity:0;pointer-events:none;";
  const imported = document.importNode(svgEl, true);
  if (!imported.getAttribute("width")) imported.setAttribute("width", "1024");
  if (!imported.getAttribute("height")) imported.setAttribute("height", "1024");
  host.appendChild(imported);
  document.body.appendChild(host);

  const subpaths = [];
  try {
    const vb = getSvgViewBox(imported);
    let rootInv = null;
    try {
      const rootCTM = imported.getScreenCTM?.();
      if (rootCTM) rootInv = rootCTM.inverse();
    } catch {
      rootInv = null;
    }

    const elements = imported.querySelectorAll(
      "path, circle, ellipse, rect, polygon, polyline, line"
    );

    const pushSegment = (pts, colorInfo) => {
      if (pts.length < 4) return;
      if (colorInfo.isWhite && isFullCanvasBox(pts, vb)) return;
      subpaths.push({
        pts,
        color: colorInfo.color,
        isWhite: colorInfo.isWhite,
        useSchemeColor: colorInfo.useSchemeColor,
      });
    };

    for (const el of elements) {
      if (typeof el.getTotalLength !== "function" || typeof el.getPointAtLength !== "function") {
        continue;
      }

      const colorInfo = extractElementColor(el);
      if (colorInfo.skip) continue;

      let total = 0;
      try {
        total = el.getTotalLength();
      } catch {
        continue;
      }
      if (!Number.isFinite(total) || total <= 0) continue;

      let matrix = null;
      try {
        const elCTM = el.getScreenCTM?.();
        if (rootInv && elCTM) {
          matrix = rootInv.multiply(elCTM);
        } else if (el.getCTM) {
          matrix = el.getCTM();
        }
      } catch {
        matrix = null;
      }

      let refSize = 1000;
      try {
        const bbox = el.getBBox();
        refSize = Math.max(bbox.width, bbox.height, 1);
      } catch {
        refSize = Math.max(total / 4, 1);
      }

      const targetStep = Math.max(refSize / 220, total / 6000);
      const count = Math.max(24, Math.min(6000, Math.ceil(total / targetStep)));
      const actualStep = total / count;
      const jumpThreshold = actualStep * 1.8 + 0.5;

      let currentPts = [];
      let prevLocal = null;

      for (let i = 0; i <= count; i++) {
        const localPt = el.getPointAtLength((i / count) * total);
        if (!Number.isFinite(localPt.x) || !Number.isFinite(localPt.y)) continue;

        if (prevLocal) {
          const distLocal = Math.hypot(localPt.x - prevLocal.x, localPt.y - prevLocal.y);
          if (distLocal > jumpThreshold) {
            pushSegment(currentPts, colorInfo);
            currentPts = [];
          }
        }

        currentPts.push(applyMatrix(localPt, matrix));
        prevLocal = localPt;
      }

      pushSegment(currentPts, colorInfo);
    }
  } finally {
    host.remove();
  }

  return subpaths;
}

function getEffectiveColor(baseColor, isWhite, useSchemeColor, scheme, mode = "line") {
  let c;
  if (useSchemeColor) {
    c = new THREE.Color(scheme.lineColor);
  } else if (isWhite) {
    c = new THREE.Color(scheme.whiteColor);
  } else {
    c = baseColor.clone();
    if (isRedDominant(c) && scheme.name === "slate") {
      c.setRGB(1.0, 0.03, 0.06);
    }
    if (scheme.name === "default") {
      const hsl = { h: 0, s: 0, l: 0 };
      c.getHSL(hsl);
      c.setHSL(hsl.h, Math.min(1, hsl.s), Math.min(hsl.l, 0.42));
    }
  }

  if (scheme.name === "slate") {
    if (mode === "line") {
      if (isRedDominant(c)) c.multiplyScalar(scheme.redLineIntensity);
      else if (isYellowDominant(c)) c.multiplyScalar(scheme.yellowLineIntensity);
      else if (isWhite) c.multiplyScalar(scheme.whiteLineIntensity);
      else c.multiplyScalar(scheme.lineIntensity);
    } else if (mode === "pulse") {
      if (isRedDominant(c)) c.multiplyScalar(1.75);
      else if (isYellowDominant(c)) c.multiplyScalar(1.55);
      else c.multiplyScalar(1.38);
    }
  }
  return c;
}

// Déformation organique purement fonction de (rx, ry, t) :
// deux tracés superposés (ex: bouche verte + langue rouge) restent 100 % verrouillés.
const warpOut = { x: 0, y: 0, waveHit: 0 };
function computeWarp(rx, ry, elapsed, waveOriginY, waveRadius, waveStrength) {
  const breathe = Math.sin(elapsed * 1.35) * 0.011;
  const hornWeight = Math.max(0, ry + 0.25);
  const swayX = Math.sin(elapsed * 1.7 + ry * 2.1) * 0.007 * hornWeight;
  const swayY = Math.cos(elapsed * 1.2 + rx * 1.8) * 0.004;

  const dx = rx;
  const dy = ry - waveOriginY;
  const dist = Math.hypot(dx, dy);
  let waveHit = 0;

  if (waveStrength > 0.001) {
    const band = Math.abs(dist - waveRadius);
    if (band < 0.28) {
      const n = Math.cos((band / 0.28) * Math.PI * 0.5);
      waveHit = n * n * waveStrength;
    }
  }

  const invDist = dist > 0.0001 ? 1 / dist : 0;
  const radialPush = waveHit * 0.024;

  warpOut.x = rx * (1 + breathe) + swayX + dx * invDist * radialPush;
  warpOut.y = ry * (1 + breathe) + swayY + dy * invDist * radialPush;
  warpOut.waveHit = waveHit;
  return warpOut;
}

function sampleRestPoint(restXY, pointCount, floatIdx, closed, out) {
  if (closed) {
    const span = pointCount - 1;
    const wrapped = ((floatIdx % span) + span) % span;
    const i0 = Math.floor(wrapped);
    const i1 = (i0 + 1) % span;
    const f = wrapped - i0;
    out.x = restXY[i0 * 2] + (restXY[i1 * 2] - restXY[i0 * 2]) * f;
    out.y = restXY[i0 * 2 + 1] + (restXY[i1 * 2 + 1] - restXY[i0 * 2 + 1]) * f;
    return out;
  }
  const clamped = Math.max(0, Math.min(pointCount - 1, floatIdx));
  const i0 = Math.floor(clamped);
  const i1 = Math.min(pointCount - 1, i0 + 1);
  const f = clamped - i0;
  out.x = restXY[i0 * 2] + (restXY[i1 * 2] - restXY[i0 * 2]) * f;
  out.y = restXY[i0 * 2 + 1] + (restXY[i1 * 2 + 1] - restXY[i0 * 2 + 1]) * f;
  return out;
}

function createParticleTexture() {
  const size = 32;
  const c = document.createElement("canvas");
  c.width = size;
  c.height = size;
  const ctx = c.getContext("2d");
  const g = ctx.createRadialGradient(size / 2, size / 2, 0, size / 2, size / 2, size / 2);
  g.addColorStop(0, "rgba(255,255,255,1)");
  g.addColorStop(0.35, "rgba(255,255,255,0.65)");
  g.addColorStop(1, "rgba(255,255,255,0)");
  ctx.fillStyle = g;
  ctx.fillRect(0, 0, size, size);
  const tex = new THREE.CanvasTexture(c);
  tex.needsUpdate = true;
  return tex;
}

function createOzoneParticles(scheme, count = 95) {
  const positions = new Float32Array(count * 3);
  const colors = new Float32Array(count * 3);
  const meta = [];

  for (let i = 0; i < count; i++) {
    const angle = Math.random() * Math.PI * 2;
    const radius = 0.25 + Math.pow(Math.random(), 0.7) * 1.25;
    const x = Math.cos(angle) * radius * 1.1;
    const y = (Math.random() - 0.5) * 2.3;
    const z = -0.65 + Math.random() * 0.95;

    positions[i * 3] = x;
    positions[i * 3 + 1] = y;
    positions[i * 3 + 2] = z;

    meta.push({
      x,
      y,
      z,
      vy: 0.04 + Math.random() * 0.085,
      vx: (Math.random() - 0.5) * 0.03,
      phase: Math.random() * Math.PI * 2,
      sway: 0.02 + Math.random() * 0.045,
      colorIdx: i % scheme.particleColors.length,
    });
  }

  const geo = new THREE.BufferGeometry();
  geo.setAttribute("position", new THREE.BufferAttribute(positions, 3));
  geo.setAttribute("color", new THREE.BufferAttribute(colors, 3));

  const mat = new THREE.PointsMaterial({
    size: 0.034,
    map: createParticleTexture(),
    vertexColors: true,
    transparent: true,
    opacity: scheme.particleOpacity,
    depthTest: false,
    depthWrite: false,
    sizeAttenuation: true,
    blending: THREE.NormalBlending,
  });

  const points = new THREE.Points(geo, mat);
  points.renderOrder = 0;

  const system = { points, geo, mat, meta };
  recolorParticles(system, scheme);
  return system;
}

function recolorParticles(system, scheme) {
  const col = system.geo.attributes.color.array;
  const tmp = new THREE.Color();
  for (let i = 0; i < system.meta.length; i++) {
    const hex = scheme.particleColors[system.meta[i].colorIdx % scheme.particleColors.length];
    tmp.setHex(hex);
    col[i * 3] = tmp.r;
    col[i * 3 + 1] = tmp.g;
    col[i * 3 + 2] = tmp.b;
  }
  system.mat.opacity = scheme.particleOpacity;
  system.geo.attributes.color.needsUpdate = true;
}

function updateOzoneParticles(system, dt, elapsed, waveOriginY, waveRadius, waveStrength) {
  const pos = system.geo.attributes.position.array;
  const meta = system.meta;

  for (let i = 0; i < meta.length; i++) {
    const m = meta[i];
    m.y += m.vy * dt;
    m.x += m.vx * dt;

    if (m.y > 1.25) {
      m.y = -1.25;
      m.x = (Math.random() - 0.5) * 2.4;
    }
    if (m.x > 1.45) m.x = -1.45;
    if (m.x < -1.45) m.x = 1.45;

    let px = m.x + Math.sin(elapsed * 0.9 + m.phase) * m.sway;
    let py = m.y;

    if (waveStrength > 0.001) {
      const dx = px;
      const dy = py - waveOriginY;
      const dist = Math.hypot(dx, dy);
      const band = Math.abs(dist - waveRadius);
      if (band < 0.35 && dist > 0.001) {
        const push = (1 - band / 0.35) * waveStrength * 0.06;
        px += (dx / dist) * push;
        py += (dy / dist) * push;
      }
    }

    pos[i * 3] = px;
    pos[i * 3 + 1] = py;
    pos[i * 3 + 2] = m.z;
  }
  system.geo.attributes.position.needsUpdate = true;
}

function createPulseRing(waveOriginY, scheme) {
  const segments = 72;
  const pts = [];
  for (let i = 0; i <= segments; i++) {
    const a = (i / segments) * Math.PI * 2;
    pts.push(new THREE.Vector3(Math.cos(a), Math.sin(a), 0));
  }
  const geo = new THREE.BufferGeometry().setFromPoints(pts);
  const mat = new THREE.LineBasicMaterial({
    color: scheme.auraColor,
    transparent: true,
    opacity: 0,
    depthTest: false,
    depthWrite: false,
    blending: THREE.NormalBlending,
  });
  const line = new THREE.Line(geo, mat);
  line.position.set(0, waveOriginY, -0.08);
  line.renderOrder = 0;
  return line;
}

function buildSvgStage(svgText, scheme) {
  const container = new THREE.Group();
  const auraGroup = new THREE.Group();
  auraGroup.position.z = -0.16;
  container.add(auraGroup);

  const rawSubpaths = sampleSvgSubpaths(svgText);
  if (!rawSubpaths.length) {
    return {
      container,
      auraGroup,
      lines: [],
      auraLines: [],
      pulses: [],
      waveOriginY: 0.3,
    };
  }

  let minX = Infinity,
    maxX = -Infinity,
    minY = Infinity,
    maxY = -Infinity;
  for (const sp of rawSubpaths) {
    for (const p of sp.pts) {
      if (p.x < minX) minX = p.x;
      if (p.x > maxX) maxX = p.x;
      if (p.y < minY) minY = p.y;
      if (p.y > maxY) maxY = p.y;
    }
  }

  const cx = (minX + maxX) / 2;
  const cy = (minY + maxY) / 2;
  const scale = 2 / Math.max(maxX - minX, maxY - minY, 1);

  const normalized = [];
  let yellowYSum = 0;
  let yellowYCount = 0;

  for (const sp of rawSubpaths) {
    const pts = sp.pts.map(
      (p) => new THREE.Vector3((p.x - cx) * scale, -(p.y - cy) * scale, 0)
    );

    let worldLen = 0;
    for (let i = 1; i < pts.length; i++) {
      worldLen += pts[i].distanceTo(pts[i - 1]);
    }
    if (worldLen < 0.015) continue;

    const avgSeg = worldLen / Math.max(pts.length - 1, 1);
    const endGap = pts[0].distanceTo(pts[pts.length - 1]);
    const closed = endGap <= Math.max(avgSeg * 3.5, 0.035);
    if (closed && endGap > 0.0001) {
      pts.push(pts[0].clone());
    }

    if (isYellowDominant(sp.color)) {
      for (const p of pts) {
        yellowYSum += p.y;
        yellowYCount++;
      }
    }

    normalized.push({
      pts,
      worldLen,
      avgSeg,
      closed,
      baseColor: sp.color,
      isWhite: sp.isWhite,
      useSchemeColor: sp.useSchemeColor,
      isRed: isRedDominant(sp.color),
      isYellow: isYellowDominant(sp.color),
      order: getColorRenderOrder(sp.color, sp.isWhite, sp.useSchemeColor),
    });
  }

  normalized.sort((a, b) => b.worldLen - a.worldLen);

  // Centre de l'onde calé sur l'anneau frontal doré s'il est détecté
  const waveOriginY = yellowYCount > 0 ? yellowYSum / yellowYCount : 0.32;

  const lines = [];
  const auraLines = [];
  const pulses = [];
  const maxPulses = 56;

  normalized.forEach((item, idx) => {
    const {
      pts,
      worldLen,
      avgSeg,
      closed,
      baseColor,
      isWhite,
      useSchemeColor,
      isRed,
      isYellow,
      order,
    } = item;

    const n = pts.length;
    const restXY = new Float32Array(n * 2);
    const positions = new Float32Array(n * 3);
    const colors = new Float32Array(n * 3);
    const drawColor = getEffectiveColor(baseColor, isWhite, useSchemeColor, scheme, "line");

    for (let i = 0; i < n; i++) {
      restXY[i * 2] = pts[i].x;
      restXY[i * 2 + 1] = pts[i].y;
      positions[i * 3] = pts[i].x;
      positions[i * 3 + 1] = pts[i].y;
      positions[i * 3 + 2] = 0;
      colors[i * 3] = drawColor.r;
      colors[i * 3 + 1] = drawColor.g;
      colors[i * 3 + 2] = drawColor.b;
    }

    const lineGeo = new THREE.BufferGeometry();
    lineGeo.setAttribute("position", new THREE.BufferAttribute(positions, 3));
    lineGeo.setAttribute("color", new THREE.BufferAttribute(colors, 3));

    const lineMat = new THREE.LineBasicMaterial({
      vertexColors: true,
      transparent: false,
      depthTest: false,
      depthWrite: false,
      blending: THREE.NormalBlending,
    });
    const line = new THREE.Line(lineGeo, lineMat);
    line.renderOrder = order;
    container.add(line);

    const intro = getIntroTiming(baseColor, isWhite, useSchemeColor, idx);

    lines.push({
      line,
      geo: lineGeo,
      restXY,
      pointCount: n,
      baseColor,
      isWhite,
      useSchemeColor,
      isRed,
      isYellow,
      drawColor,
      introStart: intro.start,
      introDuration: intro.duration,
    });

    // Écho holographique sur les plus grands contours (cornes, tête, anneau)
    if (auraLines.length < 7 && worldLen > 0.35 && !isRed) {
      const auraGeo = new THREE.BufferGeometry().setFromPoints(pts);
      const auraMat = new THREE.LineBasicMaterial({
        color: scheme.auraColor,
        transparent: true,
        opacity: scheme.auraOpacity,
        depthTest: false,
        depthWrite: false,
        blending: THREE.NormalBlending,
      });
      const auraLine = new THREE.Line(auraGeo, auraMat);
      auraLine.renderOrder = 0;
      auraGroup.add(auraLine);
      auraLines.push({ line: auraLine, mat: auraMat });
    }

    // Impulsions d'énergie le long de chaque élément (1 ou 2 sur les plus longs contours)
    if (pulses.length < maxPulses && worldLen >= 0.045 && n >= 8) {
      const pulseCountOnPath = worldLen > 1.8 && pulses.length + 2 <= maxPulses ? 2 : 1;
      const desiredTailWorld = Math.min(0.38, Math.max(0.045, worldLen * 0.26));
      const tailLen = Math.max(
        8,
        Math.min(70, Math.floor(desiredTailWorld / Math.max(avgSeg, 0.0015)), n - 1)
      );
      const baseWorldSpeed = Math.min(0.7, Math.max(0.11, worldLen * 0.28));
      const loopSpan = closed ? n - 1 : n;
      const cycleLen = closed ? loopSpan : n + tailLen;

      for (let k = 0; k < pulseCountOnPath; k++) {
        const pPositions = new Float32Array(tailLen * 3);
        const pColors = new Float32Array(tailLen * 4);
        const pulseGeo = new THREE.BufferGeometry();
        pulseGeo.setAttribute("position", new THREE.BufferAttribute(pPositions, 3));
        pulseGeo.setAttribute("color", new THREE.BufferAttribute(pColors, 4));

        const pulseMat = new THREE.LineBasicMaterial({
          vertexColors: true,
          transparent: true,
          depthTest: false,
          depthWrite: false,
          blending: THREE.NormalBlending,
        });
        const pulseLine = new THREE.Line(pulseGeo, pulseMat);
        pulseLine.renderOrder = 10 + order;
        container.add(pulseLine);

        const speedVariation = 0.85 + (((idx + k * 5) * 17) % 10) * 0.035;
        const speedPts = (baseWorldSpeed * speedVariation) / Math.max(avgSeg, 0.0015);
        const phaseOffset = (((idx * 0.6180339 + k * 0.5) % 1) + 1) % 1;

        pulses.push({
          restXY,
          pointCount: n,
          closed,
          tailLen,
          cycleLen,
          geo: pulseGeo,
          mat: pulseMat,
          baseColor,
          isWhite,
          useSchemeColor,
          introReadyAt: intro.start + intro.duration * 0.85,
          progress: phaseOffset * cycleLen,
          speedPts,
        });
      }
    }
  });

  return { container, auraGroup, lines, auraLines, pulses, waveOriginY };
}

const sampleOut = { x: 0, y: 0 };

function updateLinesAndPulses(
  stage,
  dt,
  elapsed,
  introTime,
  waveRadius,
  waveStrength,
  scheme
) {
  const isSlate = scheme.name === "slate";
  const redBreath = 1 + Math.sin(elapsed * 2.8) * 0.14;
  const goldShimmer = 1 + Math.sin(elapsed * 2.1 + 1.2) * 0.12;

  for (const item of stage.lines) {
    const tIntro = easeOutCubic((introTime - item.introStart) / item.introDuration);
    const drawCount = Math.max(0, Math.floor(item.pointCount * tIntro));
    item.geo.setDrawRange(0, drawCount);
    if (drawCount < 2) continue;

    const pos = item.geo.attributes.position.array;
    const col = item.geo.attributes.color.array;
    const rest = item.restXY;
    const c = item.drawColor;

    let baseMult = 1;
    if (isSlate) {
      if (item.isRed) baseMult = redBreath;
      else if (item.isYellow) baseMult = goldShimmer;
    }

    for (let i = 0; i < drawCount; i++) {
      const w = computeWarp(
        rest[i * 2],
        rest[i * 2 + 1],
        elapsed,
        stage.waveOriginY,
        waveRadius,
        waveStrength
      );
      pos[i * 3] = w.x;
      pos[i * 3 + 1] = w.y;
      pos[i * 3 + 2] = 0;

      const mult = isSlate ? baseMult + w.waveHit * 1.15 : 1;
      col[i * 3] = c.r * mult;
      col[i * 3 + 1] = c.g * mult;
      col[i * 3 + 2] = c.b * mult;
    }

    item.geo.attributes.position.needsUpdate = true;
    item.geo.attributes.color.needsUpdate = true;
  }

  for (const p of stage.pulses) {
    const readyAlpha = Math.max(0, Math.min(1, (introTime - p.introReadyAt) / 0.45));
    p.progress = (p.progress + p.speedPts * dt) % p.cycleLen;

    const pos = p.geo.attributes.position.array;
    const col = p.geo.attributes.color.array;
    const pulseColor = getEffectiveColor(
      p.baseColor,
      p.isWhite,
      p.useSchemeColor,
      scheme,
      "pulse"
    );

    for (let i = 0; i < p.tailLen; i++) {
      const samplePos = p.progress - i;
      sampleRestPoint(p.restXY, p.pointCount, samplePos, p.closed, sampleOut);
      const w = computeWarp(
        sampleOut.x,
        sampleOut.y,
        elapsed,
        stage.waveOriginY,
        waveRadius,
        waveStrength
      );

      // Profil d'impulsion effilé : tête très brillante qui s'étire en fondu net
      const ratio = i / p.tailLen;
      let alpha = Math.pow(1 - ratio, 2.0) * readyAlpha;
      const tipBoost = i < 3 && isSlate ? 1 + (1 - i / 3) * 0.45 : 1;

      if (!p.closed && (samplePos < 0 || samplePos > p.pointCount - 1)) {
        alpha = 0;
      }

      pos[i * 3] = w.x;
      pos[i * 3 + 1] = w.y;
      pos[i * 3 + 2] = 0;

      col[i * 4] = pulseColor.r * tipBoost;
      col[i * 4 + 1] = pulseColor.g * tipBoost;
      col[i * 4 + 2] = pulseColor.b * tipBoost;
      col[i * 4 + 3] = alpha;
    }

    p.geo.attributes.position.needsUpdate = true;
    p.geo.attributes.color.needsUpdate = true;
  }
}

async function start(section) {
  const canvas = section.querySelector(".neon-hero__canvas");
  const svgUrl = section.dataset.svg;
  if (!canvas || canvas.dataset.started) return;
  canvas.dataset.started = "1";

  let renderer;
  try {
    renderer = new THREE.WebGLRenderer({
      canvas,
      antialias: true,
      powerPreference: "high-performance",
    });
  } catch (err) {
    console.error("[neon-hero] WebGLRenderer impossible :", err);
    return;
  }
  renderer.setPixelRatio(Math.min(window.devicePixelRatio || 1, 1.5));
  renderer.toneMapping = THREE.NoToneMapping;

  const scene = new THREE.Scene();
  scene.background = new THREE.Color();
  const camera = new THREE.PerspectiveCamera(40, 1, 0.1, 20);
  camera.position.set(0, 0, 3.4);

  const group = new THREE.Group();
  scene.add(group);

  const composer = new EffectComposer(renderer);
  composer.addPass(new RenderPass(scene, camera));
  const bloom = new UnrealBloomPass(new THREE.Vector2(1, 1), 0.95, 0.55, 0.22);
  composer.addPass(bloom);
  composer.addPass(new OutputPass());

  const initialScheme = currentScheme();
  let stage = {
    container: new THREE.Group(),
    auraGroup: new THREE.Group(),
    lines: [],
    auraLines: [],
    pulses: [],
    waveOriginY: 0.3,
  };

  if (svgUrl) {
    try {
      const res = await fetch(svgUrl);
      if (!res.ok) {
        throw new Error(`HTTP ${res.status} sur ${svgUrl}`);
      }
      const svgText = await res.text();
      stage = buildSvgStage(svgText, initialScheme);
    } catch (err) {
      console.error("[neon-hero] Échec chargement SVG :", svgUrl, err);
    }
  } else {
    console.warn("[neon-hero] Attribut data-svg manquant sur .neon-hero");
  }

  const particles = createOzoneParticles(initialScheme, 95);
  const pulseRing = createPulseRing(stage.waveOriginY, initialScheme);
  group.add(particles.points);
  group.add(pulseRing);
  group.add(stage.container);

  const reduced = window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  let introTime = reduced ? 10 : 0;

  // État de l'onde énergétique (auto toutes les ~7.5s + au clic)
  const wave = {
    active: false,
    time: 0,
    duration: 1.45,
    maxRadius: 2.35,
    cooldown: 2.2,
    strengthBoost: 1,
  };

  const triggerWave = (boost = 1) => {
    wave.active = true;
    wave.time = 0;
    wave.strengthBoost = boost;
    wave.cooldown = 7.5;
  };

  section.addEventListener("click", (event) => {
    if (reduced || event.target.closest("a, button")) return;
    triggerWave(1.35);
  });

  const applyScheme = () => {
    const scheme = currentScheme();
    scene.background.set(scheme.background);
    bloom.enabled = scheme.bloom;
    for (const item of stage.lines) {
      item.drawColor = getEffectiveColor(
        item.baseColor,
        item.isWhite,
        item.useSchemeColor,
        scheme,
        "line"
      );
    }
    for (const a of stage.auraLines) {
      a.mat.color.setHex(scheme.auraColor);
      a.mat.opacity = scheme.auraOpacity;
    }
    pulseRing.material.color.setHex(scheme.auraColor);
    recolorParticles(particles, scheme);
    updateLinesAndPulses(stage, 0, 0, introTime, 0, 0, scheme);
    composer.render();
  };
  applyScheme();
  new MutationObserver(applyScheme).observe(document.body, {
    attributes: true,
    attributeFilter: ["data-md-color-scheme"],
  });

  const wide = window.matchMedia("(min-width: 60em)");
  const inner = section.querySelector(".neon-hero__inner");
  const resize = () => {
    const w = section.clientWidth;
    const h = section.clientHeight;
    if (!w || !h) return;
    renderer.setSize(w, h, false);
    composer.setSize(w, h);
    bloom.resolution.set(w, h);
    camera.aspect = w / h;
    camera.updateProjectionMatrix();
    const halfHeight = Math.tan((camera.fov * Math.PI) / 360) * camera.position.z;
    const halfWidth = halfHeight * camera.aspect;
    const worldY = (px) => halfHeight * (1 - (2 * px) / h);
    const top = section.getBoundingClientRect().top;
    const innerRect = inner ? inner.getBoundingClientRect() : null;
    if (wide.matches) {
      const centrePx = innerRect ? innerRect.top - top + innerRect.height / 2 : h / 2;
      group.position.set(halfWidth * 0.5, worldY(centrePx) + 0.05, 0);
      group.scale.setScalar(Math.min(1.05, halfWidth * 0.45));
    } else {
      const fade = parseFloat(getComputedStyle(section, "::after").height) || 0;
      const topPx = Math.min(Math.max(innerRect ? innerRect.bottom - top : h * 0.5, 0), h);
      const bottomPx = Math.max(topPx, h - fade);
      const regionHalf = ((bottomPx - topPx) / h) * halfHeight;
      group.position.set(0, worldY((topPx + bottomPx) / 2), 0);
      group.scale.setScalar(Math.max(0.3, Math.min(0.85 * halfWidth, 0.9 * regionHalf)));
    }
    composer.render();
  };
  const observer = new ResizeObserver(resize);
  observer.observe(section);
  if (inner) observer.observe(inner);
  resize();

  const pointer = { x: 0, y: 0 };
  section.addEventListener("pointermove", (event) => {
    const rect = section.getBoundingClientRect();
    pointer.x = ((event.clientX - rect.left) / rect.width - 0.5) * 2;
    pointer.y = ((event.clientY - rect.top) / rect.height - 0.5) * 2;
  });
  section.addEventListener("pointerleave", () => {
    pointer.x = 0;
    pointer.y = 0;
  });

  let lastTime = performance.now();
  let elapsed = 0;
  const tilt = { x: 0, y: 0 };

  const frame = (time) => {
    const now = typeof time === "number" ? time : performance.now();
    const dt = Math.min((now - lastTime) / 1000, 0.1);
    lastTime = now;
    elapsed += dt;
    introTime += dt;

    const scheme = currentScheme();

    // Gestion de l'onde radiale
    let waveRadius = 0;
    let waveStrength = 0;
    if (wave.active) {
      wave.time += dt;
      const p = wave.time / wave.duration;
      if (p >= 1) {
        wave.active = false;
        pulseRing.material.opacity = 0;
      } else {
        waveRadius = easeOutCubic(p) * wave.maxRadius;
        waveStrength = Math.sin(p * Math.PI) * wave.strengthBoost;
        pulseRing.scale.setScalar(Math.max(0.01, waveRadius * 0.85));
        pulseRing.material.opacity =
          Math.pow(1 - p, 1.6) * (scheme.name === "slate" ? 0.24 : 0.14);
      }
    } else if (introTime > 1.7) {
      wave.cooldown -= dt;
      if (wave.cooldown <= 0) {
        triggerWave(1.0);
      }
    }

    updateLinesAndPulses(stage, dt, elapsed, introTime, waveRadius, waveStrength, scheme);
    updateOzoneParticles(particles, dt, elapsed, stage.waveOriginY, waveRadius, waveStrength);

    // Parallaxe 3D fluide + léger décalage de l'écho holographique derrière la tête
    tilt.y += (pointer.x * 0.24 - tilt.y) * 0.05;
    tilt.x += (pointer.y * 0.15 - tilt.x) * 0.05;
    group.rotation.y = Math.sin(elapsed * 0.55) * 0.075 + tilt.y;
    group.rotation.x = Math.cos(elapsed * 0.42) * 0.038 + tilt.x;

    const auraBreath = 1.03 + Math.sin(elapsed * 1.35) * 0.014 + waveStrength * 0.035;
    stage.auraGroup.scale.setScalar(auraBreath);
    stage.auraGroup.position.x = -tilt.y * 0.18;
    stage.auraGroup.position.y = tilt.x * 0.14;
    const auraFade = easeOutCubic((introTime - 0.35) / 1.1);
    for (const a of stage.auraLines) {
      a.mat.opacity = (scheme.auraOpacity + waveStrength * 0.12) * auraFade;
    }

    composer.render();
  };

  if (reduced) {
    updateLinesAndPulses(stage, 0, 0, introTime, 0, 0, currentScheme());
    composer.render();
    return;
  }

  new IntersectionObserver(
    ([entry]) => {
      if (entry.isIntersecting) lastTime = performance.now();
      renderer.setAnimationLoop(entry.isIntersecting ? frame : null);
    },
    { threshold: 0.05 }
  ).observe(section);
}

function init() {
  document.querySelectorAll(".neon-hero").forEach(start);
}

if (window.document$ && typeof window.document$.subscribe === "function") {
  window.document$.subscribe(init);
} else {
  init();
}