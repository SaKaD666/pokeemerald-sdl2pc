import * as THREE from "three";
import { EffectComposer } from "three/addons/postprocessing/EffectComposer.js";
import { RenderPass } from "three/addons/postprocessing/RenderPass.js";
import { UnrealBloomPass } from "three/addons/postprocessing/UnrealBloomPass.js";
import { OutputPass } from "three/addons/postprocessing/OutputPass.js";

// Distance max (repère [-1, 1]) pour considérer qu'un trait recouvre un autre tracé
const OVERLAP_MASK_RADIUS = 0.01;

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
  if (isRedDominant(baseColor)) return { start: 0.95, duration: 0.6 };
  if (isYellowDominant(baseColor)) return { start: 0.62, duration: 0.65 };
  if (isWhite) return { start: 0.42, duration: 0.65 };
  return { start: (idx % 6) * 0.04, duration: 1.0 };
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

// Précalcule pour chaque sommet d'un tracé quel tracé de priorité supérieure le recouvre
// et à quel index exact le recouvrement a lieu pendant l'animation d'intro.
function computeOverlapMasks(lines, radius = OVERLAP_MASK_RADIUS) {
  const radiusSq = radius * radius;
  const boxes = lines.map((item) => {
    const r = item.restXY;
    let minX = Infinity,
      maxX = -Infinity,
      minY = Infinity,
      maxY = -Infinity;
    for (let i = 0; i < item.pointCount; i++) {
      const x = r[i * 2];
      const y = r[i * 2 + 1];
      if (x < minX) minX = x;
      if (x > maxX) maxX = x;
      if (y < minY) minY = y;
      if (y > maxY) maxY = y;
    }
    return { minX, maxX, minY, maxY };
  });

  for (let a = 0; a < lines.length; a++) {
    const lineA = lines[a];
    const boxA = boxes[a];
    const coverLine = new Array(lineA.pointCount).fill(null);
    const coverIdx = new Float32Array(lineA.pointCount);
    const coverOrder = new Uint8Array(lineA.pointCount);

    for (let b = 0; b < lines.length; b++) {
      const lineB = lines[b];
      if (lineB.order <= lineA.order) continue;
      const boxB = boxes[b];
      if (
        boxA.maxX + radius < boxB.minX ||
        boxA.minX - radius > boxB.maxX ||
        boxA.maxY + radius < boxB.minY ||
        boxA.minY - radius > boxB.maxY
      ) {
        continue;
      }

      const rA = lineA.restXY;
      const rB = lineB.restXY;
      const nB = lineB.pointCount;

      for (let i = 0; i < lineA.pointCount; i++) {
        // Garde le premier tracé supérieur dans l'ordre (ex: vert -> blanc -> rouge)
        if (coverLine[i] && coverOrder[i] < lineB.order) continue;

        const px = rA[i * 2];
        const py = rA[i * 2 + 1];
        if (
          px < boxB.minX - radius ||
          px > boxB.maxX + radius ||
          py < boxB.minY - radius ||
          py > boxB.maxY + radius
        ) {
          continue;
        }

        let bestDistSq = radiusSq;
        let bestIdx = -1;

        for (let j = 0; j < nB - 1; j++) {
          const ax = rB[j * 2];
          const ay = rB[j * 2 + 1];
          const bx = rB[(j + 1) * 2];
          const by = rB[(j + 1) * 2 + 1];
          const vx = bx - ax;
          const vy = by - ay;
          const lenSq = vx * vx + vy * vy;
          let t = 0;
          if (lenSq > 1e-10) {
            t = Math.max(0, Math.min(1, ((px - ax) * vx + (py - ay) * vy) / lenSq));
          }
          const dx = px - (ax + vx * t);
          const dy = py - (ay + vy * t);
          const dSq = dx * dx + dy * dy;
          if (dSq <= bestDistSq) {
            bestDistSq = dSq;
            bestIdx = j + t;
          }
        }

        if (bestIdx >= 0) {
          coverLine[i] = lineB;
          coverIdx[i] = bestIdx;
          coverOrder[i] = lineB.order;
        }
      }
    }

    let coveredCount = 0;
    for (let i = 0; i < lineA.pointCount; i++) {
      if (coverLine[i]) coveredCount++;
    }

    lineA.coverLine = coverLine;
    lineA.coverIdx = coverIdx;
    lineA.coveredRatio = coveredCount / lineA.pointCount;
  }
}

const warpOut = { x: 0, y: 0, waveHit: 0 };
function computeWarp(rx, ry, elapsed, waveOriginX, waveOriginY, waveRadius, waveStrength) {
  const breathe = Math.sin(elapsed * 1.35) * 0.011;
  const hornWeight = Math.max(0, ry + 0.25);
  const swayX = Math.sin(elapsed * 1.7 + ry * 2.1) * 0.007 * hornWeight;
  const swayY = Math.cos(elapsed * 1.2 + rx * 1.8) * 0.004;

  const dx = rx - waveOriginX;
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
    out.idx = i0;
    return out;
  }
  const clamped = Math.max(0, Math.min(pointCount - 1, floatIdx));
  const i0 = Math.floor(clamped);
  const i1 = Math.min(pointCount - 1, i0 + 1);
  const f = clamped - i0;
  out.x = restXY[i0 * 2] + (restXY[i1 * 2] - restXY[i0 * 2]) * f;
  out.y = restXY[i0 * 2 + 1] + (restXY[i1 * 2 + 1] - restXY[i0 * 2 + 1]) * f;
  out.idx = i0;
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

function updateOzoneParticles(
  system,
  dt,
  elapsed,
  waveOriginX,
  waveOriginY,
  waveRadius,
  waveStrength
) {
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
      const dx = px - waveOriginX;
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

function createPulseRing(waveOriginX, waveOriginY, scheme) {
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
  line.position.set(waveOriginX, waveOriginY, -0.08);
  line.renderOrder = 0;
  return line;
}

function buildStageFromJson(data, scheme) {
  const container = new THREE.Group();
  const auraGroup = new THREE.Group();
  auraGroup.position.z = -0.16;
  container.add(auraGroup);

  const waveOriginX = data?.waveOrigin?.[0] ?? 0;
  const waveOriginY = data?.waveOrigin?.[1] ?? -0.61;
  const items = Array.isArray(data?.paths) ? data.paths : [];

  const lines = [];
  const auraLines = [];
  const pulses = [];
  const maxPulses = 56;

  items.forEach((item, idx) => {
    const restXY = new Float32Array(item.pts);
    const n = restXY.length / 2;
    if (n < 4) return;

    const baseColor = new THREE.Color(item.c);
    const isWhite = isNearWhite(baseColor);
    const useSchemeColor = isNearBlack(baseColor);
    const isRed = isRedDominant(baseColor);
    const isYellow = isYellowDominant(baseColor);
    const order = getColorRenderOrder(baseColor, isWhite, useSchemeColor);
    const worldLen = item.len || 0.1;
    const avgSeg = worldLen / Math.max(n - 1, 1);
    const closed = Boolean(item.closed);

    const positions = new Float32Array(n * 3);
    const colors = new Float32Array(n * 4);
    const drawColor = getEffectiveColor(baseColor, isWhite, useSchemeColor, scheme, "line");

    for (let i = 0; i < n; i++) {
      positions[i * 3] = restXY[i * 2];
      positions[i * 3 + 1] = restXY[i * 2 + 1];
      positions[i * 3 + 2] = 0;
      colors[i * 4] = drawColor.r;
      colors[i * 4 + 1] = drawColor.g;
      colors[i * 4 + 2] = drawColor.b;
      colors[i * 4 + 3] = 1;
    }

    const lineGeo = new THREE.BufferGeometry();
    lineGeo.setAttribute("position", new THREE.BufferAttribute(positions, 3));
    lineGeo.setAttribute("color", new THREE.BufferAttribute(colors, 4));

    const lineMat = new THREE.LineBasicMaterial({
      vertexColors: true,
      transparent: true,
      depthTest: false,
      depthWrite: false,
      blending: THREE.NormalBlending,
    });
    const line = new THREE.Line(lineGeo, lineMat);
    line.renderOrder = order;
    container.add(line);

    const intro = getIntroTiming(baseColor, isWhite, useSchemeColor, idx);

    lines.push({
      idx,
      line,
      geo: lineGeo,
      restXY,
      pointCount: n,
      worldLen,
      avgSeg,
      closed,
      order,
      baseColor,
      isWhite,
      useSchemeColor,
      isRed,
      isYellow,
      drawColor,
      introStart: intro.start,
      introDuration: intro.duration,
      tIntro: 0,
      drawFloat: 0,
      drawCount: 0,
      vertexAlphas: new Float32Array(n).fill(1),
      coverLine: null,
      coverIdx: null,
      coveredRatio: 0,
    });
  });

  computeOverlapMasks(lines);

  for (const item of lines) {
    // Pas d'écho ni d'impulsion fantôme sur un doublon entièrement recouvert
    if (item.coveredRatio > 0.8) continue;

    if (auraLines.length < 7 && item.worldLen > 0.35 && !item.isRed) {
      const auraGeo = new THREE.BufferGeometry();
      const basePos = item.geo.attributes.position.array.slice();
      auraGeo.setAttribute("position", new THREE.BufferAttribute(basePos, 3));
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

    if (pulses.length < maxPulses && item.worldLen >= 0.045 && item.pointCount >= 8) {
      const n = item.pointCount;
      const pulseCountOnPath = item.worldLen > 1.8 && pulses.length + 2 <= maxPulses ? 2 : 1;
      const desiredTailWorld = Math.min(0.38, Math.max(0.045, item.worldLen * 0.26));
      const tailLen = Math.max(
        8,
        Math.min(70, Math.floor(desiredTailWorld / Math.max(item.avgSeg, 0.0015)), n - 1)
      );
      const baseWorldSpeed = Math.min(0.7, Math.max(0.11, item.worldLen * 0.28));
      const loopSpan = item.closed ? n - 1 : n;
      const cycleLen = item.closed ? loopSpan : n + tailLen;
      const pulseColor = getEffectiveColor(
        item.baseColor,
        item.isWhite,
        item.useSchemeColor,
        scheme,
        "pulse"
      );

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
        pulseLine.renderOrder = 10 + item.order;
        container.add(pulseLine);

        const speedVariation = 0.85 + (((item.idx + k * 5) * 17) % 10) * 0.035;
        const speedPts = (baseWorldSpeed * speedVariation) / Math.max(item.avgSeg, 0.0015);
        const phaseOffset = (((item.idx * 0.6180339 + k * 0.5) % 1) + 1) % 1;

        pulses.push({
          lineItem: item,
          restXY: item.restXY,
          pointCount: n,
          closed: item.closed,
          tailLen,
          cycleLen,
          geo: pulseGeo,
          mat: pulseMat,
          baseColor: item.baseColor,
          isWhite: item.isWhite,
          useSchemeColor: item.useSchemeColor,
          pulseColor,
          introReadyAt: item.introStart + item.introDuration * 0.85,
          progress: phaseOffset * cycleLen,
          speedPts,
        });
      }
    }
  }

  return { container, auraGroup, lines, auraLines, pulses, waveOriginX, waveOriginY };
}

const sampleOut = { x: 0, y: 0, idx: 0 };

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

  // Passe 1 : avancement d'intro de chaque tracé (pour synchroniser l'écrasement au sommet près)
  for (const item of stage.lines) {
    item.tIntro = easeOutCubic((introTime - item.introStart) / item.introDuration);
    item.drawFloat = item.pointCount * item.tIntro;
    item.drawCount = Math.max(0, Math.floor(item.drawFloat));
  }

  // Passe 2 : géométrie + couleurs + effacement progressif sous les tracés supérieurs
  for (const item of stage.lines) {
    const drawCount = item.drawCount;
    item.geo.setDrawRange(0, drawCount);
    if (drawCount < 2) continue;

    const pos = item.geo.attributes.position.array;
    const col = item.geo.attributes.color.array;
    const rest = item.restXY;
    const c = item.drawColor;
    const coverLine = item.coverLine;
    const coverIdx = item.coverIdx;
    const vAlphas = item.vertexAlphas;
    const isDrawing = item.tIntro < 1;

    let baseMult = 1;
    if (isSlate) {
      if (item.isRed) baseMult = redBreath;
      else if (item.isYellow) baseMult = goldShimmer;
    }

    for (let i = 0; i < drawCount; i++) {
      let alpha = 1;
      const cl = coverLine ? coverLine[i] : null;
      if (cl) {
        if (cl.tIntro >= 1) {
          alpha = 0;
        } else if (cl.drawFloat > coverIdx[i]) {
          alpha = Math.max(0, 1 - (cl.drawFloat - coverIdx[i]) / 3);
        }
      }
      vAlphas[i] = alpha;

      const w = computeWarp(
        rest[i * 2],
        rest[i * 2 + 1],
        elapsed,
        stage.waveOriginX,
        stage.waveOriginY,
        waveRadius,
        waveStrength
      );
      pos[i * 3] = w.x;
      pos[i * 3 + 1] = w.y;
      pos[i * 3 + 2] = 0;

      // Léger éclat sur la pointe en train de repeindre un contour pendant l'intro
      let tipBoost = 1;
      if (isDrawing && isSlate && drawCount - i <= 5) {
        tipBoost = 1 + (1 - (drawCount - i) / 5) * 0.75;
      }

      const mult = isSlate ? (baseMult + w.waveHit * 1.15) * tipBoost : 1;
      col[i * 4] = c.r * mult;
      col[i * 4 + 1] = c.g * mult;
      col[i * 4 + 2] = c.b * mult;
      col[i * 4 + 3] = alpha;
    }

    item.geo.attributes.position.needsUpdate = true;
    item.geo.attributes.color.needsUpdate = true;
  }

  // Passe 3 : impulsions (masquées automatiquement derrière les tracés qui les recouvrent)
  for (const p of stage.pulses) {
    const readyAlpha = Math.max(0, Math.min(1, (introTime - p.introReadyAt) / 0.45));
    p.progress = (p.progress + p.speedPts * dt) % p.cycleLen;

    const pos = p.geo.attributes.position.array;
    const col = p.geo.attributes.color.array;
    const pulseColor = p.pulseColor;
    const parentAlphas = p.lineItem.vertexAlphas;

    for (let i = 0; i < p.tailLen; i++) {
      const samplePos = p.progress - i;
      sampleRestPoint(p.restXY, p.pointCount, samplePos, p.closed, sampleOut);
      const w = computeWarp(
        sampleOut.x,
        sampleOut.y,
        elapsed,
        stage.waveOriginX,
        stage.waveOriginY,
        waveRadius,
        waveStrength
      );

      const ratio = i / p.tailLen;
      let alpha = Math.pow(1 - ratio, 2.0) * readyAlpha * parentAlphas[sampleOut.idx];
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
  const dataUrl = section.dataset.json || section.dataset.svg;
  if (!canvas) return null;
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
    delete canvas.dataset.started;
    return null;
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
    waveOriginX: 0,
    waveOriginY: -0.61,
  };

  if (dataUrl) {
    try {
      const res = await fetch(dataUrl);
      if (!res.ok) throw new Error(`HTTP ${res.status} sur ${dataUrl}`);
      const json = await res.json();
      stage = buildStageFromJson(json, initialScheme);
    } catch (err) {
      console.error("[neon-hero] Échec chargement JSON :", dataUrl, err);
    }
  } else {
    console.warn("[neon-hero] Attribut data-json ou data-svg manquant sur .neon-hero");
  }

  const particles = createOzoneParticles(initialScheme, 95);
  const pulseRing = createPulseRing(stage.waveOriginX, stage.waveOriginY, initialScheme);
  group.add(particles.points);
  group.add(pulseRing);
  group.add(stage.container);

  const reduced = window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  let introTime = reduced ? 10 : 0;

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

  const onClick = (event) => {
    if (reduced || event.target.closest("a, button")) return;
    triggerWave(1.35);
  };
  section.addEventListener("click", onClick);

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
    for (const p of stage.pulses) {
      p.pulseColor = getEffectiveColor(
        p.baseColor,
        p.isWhite,
        p.useSchemeColor,
        scheme,
        "pulse"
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
  const schemeObserver = new MutationObserver(applyScheme);
  schemeObserver.observe(document.body, {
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
  const onPointerMove = (event) => {
    const rect = section.getBoundingClientRect();
    pointer.x = ((event.clientX - rect.left) / rect.width - 0.5) * 2;
    pointer.y = ((event.clientY - rect.top) / rect.height - 0.5) * 2;
  };
  const onPointerLeave = () => {
    pointer.x = 0;
    pointer.y = 0;
  };
  section.addEventListener("pointermove", onPointerMove);
  section.addEventListener("pointerleave", onPointerLeave);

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
    updateOzoneParticles(
      particles,
      dt,
      elapsed,
      stage.waveOriginX,
      stage.waveOriginY,
      waveRadius,
      waveStrength
    );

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

  const cleanup = () => {
    renderer.setAnimationLoop(null);
    observer.disconnect();
    schemeObserver.disconnect();
    section.removeEventListener("click", onClick);
    section.removeEventListener("pointermove", onPointerMove);
    section.removeEventListener("pointerleave", onPointerLeave);
    scene.traverse((object) => {
      if (!object.isMesh && !object.isLine && !object.isPoints) return;
      object.geometry?.dispose();
      const materials = Array.isArray(object.material) ? object.material : [object.material];
      for (const material of materials) {
        if (!material) continue;
        for (const value of Object.values(material)) {
          if (value?.isTexture) value.dispose();
        }
        material.dispose();
      }
    });
    composer.dispose();
    renderer.dispose();
    renderer.forceContextLoss();
    const replacement = canvas.cloneNode(false);
    delete replacement.dataset.started;
    canvas.replaceWith(replacement);
  };

  if (reduced) {
    updateLinesAndPulses(stage, 0, 0, introTime, 0, 0, currentScheme());
    composer.render();
    return cleanup;
  }

  renderer.setAnimationLoop(frame);
  return cleanup;
}

const heroLifecycles = new Map();

function init() {
  for (const [section, dispose] of heroLifecycles) {
    if (!section.isConnected) {
      dispose();
      heroLifecycles.delete(section);
    }
  }

  document.querySelectorAll(".neon-hero").forEach((section) => {
    if (heroLifecycles.has(section)) return;
    section.dataset.lifecycle = "1";
    let visible = false;
    let starting = false;
    let cleanup = null;
    let generation = 0;
    let visibilityObserver;

    const activate = async () => {
      if (!visible || starting || cleanup) return;
      starting = true;
      const currentGeneration = generation;
      let dispose;
      try {
        dispose = await start(section);
      } catch (err) {
        console.error("[neon-hero] Échec initialisation :", err);
      } finally {
        starting = false;
      }
      if (currentGeneration !== generation || !visible) {
        dispose?.();
        if (visible) activate();
      } else {
        cleanup = dispose;
      }
    };

    visibilityObserver = new IntersectionObserver(([entry]) => {
      visible = entry.isIntersecting;
      generation++;
      if (visible) {
        activate();
      } else {
        cleanup?.();
        cleanup = null;
      }
    }, { threshold: 0.05 });
    visibilityObserver.observe(section);

    heroLifecycles.set(section, () => {
      generation++;
      visible = false;
      cleanup?.();
      cleanup = null;
      visibilityObserver.disconnect();
      delete section.dataset.lifecycle;
    });
  });
}

if (window.document$ && typeof window.document$.subscribe === "function") {
  window.document$.subscribe(init);
} else {
  init();
}