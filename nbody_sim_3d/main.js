import * as THREE from 'three';
import { OrbitControls } from 'three/examples/jsm/controls/OrbitControls';
import { EffectComposer } from 'three/examples/jsm/postprocessing/EffectComposer';
import { RenderPass } from 'three/examples/jsm/postprocessing/RenderPass';
import { UnrealBloomPass } from 'three/examples/jsm/postprocessing/UnrealBloomPass';

// --- Constants ---
const NUM_BODIES = 2000;
const G = 5.0;

// --- Scene Setup ---
const scene = new THREE.Scene();
const camera = new THREE.PerspectiveCamera(75, window.innerWidth / window.innerHeight, 0.1, 1000);
camera.position.set(0, 10, 30);
const renderer = new THREE.WebGLRenderer({ canvas: document.querySelector('#bg') });
renderer.setPixelRatio(window.devicePixelRatio);
renderer.setSize(window.innerWidth, window.innerHeight);
const controls = new OrbitControls(camera, renderer.domElement);

// --- Simulation Data ---
const bodies = [];

// --- Geometry and Material ---
const geometry = new THREE.BufferGeometry();
const positions = new Float32Array(NUM_BODIES * 3);
const colors = new Float32Array(NUM_BODIES * 3);
geometry.setAttribute('position', new THREE.BufferAttribute(positions, 3));
geometry.setAttribute('color', new THREE.BufferAttribute(colors, 3));

const material = new THREE.PointsMaterial({
    size: 0.2,
    vertexColors: true,
    blending: THREE.AdditiveBlending,
    transparent: true,
    depthWrite: false,
});

const points = new THREE.Points(geometry, material);
scene.add(points);

// --- Initialization ---
function init() {
    // Central Sun
    const sunMass = 1000;
    bodies.push({
        pos: new THREE.Vector3(0, 0, 0),
        vel: new THREE.Vector3(0, 0, 0),
        acc: new THREE.Vector3(0, 0, 0),
        mass: sunMass,
    });
    positions[0] = 0; positions[1] = 0; positions[2] = 0;
    colors[0] = 1.0; colors[1] = 1.0; colors[2] = 0.0;

    // Other bodies
    for (let i = 1; i < NUM_BODIES; i++) {
        const radius = Math.random() * 15 + 5;
        const angle = Math.random() * Math.PI * 2;
        const y = (Math.random() - 0.5) * 2;
        const pos = new THREE.Vector3(Math.cos(angle) * radius, y, Math.sin(angle) * radius);

        const speed = Math.sqrt(G * sunMass / pos.length());
        const velAngle = Math.atan2(pos.z, pos.x) + Math.PI / 2;
        const vel = new THREE.Vector3(Math.cos(velAngle) * speed, 0, Math.sin(velAngle) * speed);

        bodies.push({ pos, vel, acc: new THREE.Vector3(), mass: Math.random() * 5 + 1 });
        
        positions[i * 3] = pos.x;
        positions[i * 3 + 1] = pos.y;
        positions[i * 3 + 2] = pos.z;

        const color = new THREE.Color(0x00aaff);
        colors[i * 3] = color.r;
        colors[i * 3 + 1] = color.g;
        colors[i * 3 + 2] = color.b;
    }
}

// --- Physics Update ---
function updatePhysics(dt) {
    for (let i = 0; i < bodies.length; i++) {
        bodies[i].acc.set(0, 0, 0);
    }

    for (let i = 0; i < bodies.length; i++) {
        for (let j = 0; j < bodies.length; j++) {
            if (i === j) continue;
            const dir = new THREE.Vector3().subVectors(bodies[j].pos, bodies[i].pos);
            let distSq = dir.lengthSq();
            if (distSq < 0.1) distSq = 0.1;
            const force = (G * bodies[j].mass) / distSq;
            dir.normalize().multiplyScalar(force);
            bodies[i].acc.add(dir);
        }
    }

    for (let i = 0; i < bodies.length; i++) {
        bodies[i].vel.add(bodies[i].acc.clone().multiplyScalar(dt));
        bodies[i].pos.add(bodies[i].vel.clone().multiplyScalar(dt));
    }
}

// --- Post-Processing ---
const composer = new EffectComposer(renderer);
composer.addPass(new RenderPass(scene, camera));
const bloomPass = new UnrealBloomPass(new THREE.Vector2(window.innerWidth, window.innerHeight), 1.5, 0.4, 0.85);
bloomPass.threshold = 0;
bloomPass.strength = 1.2;
bloomPass.radius = 0.5;
composer.addPass(bloomPass);

// --- Animation Loop ---
const clock = new THREE.Clock();
function animate() {
    requestAnimationFrame(animate);
    const dt = clock.getDelta();

    updatePhysics(dt);

    // Update geometry
    for (let i = 0; i < bodies.length; i++) {
        positions[i * 3] = bodies[i].pos.x;
        positions[i * 3 + 1] = bodies[i].pos.y;
        positions[i * 3 + 2] = bodies[i].pos.z;
    }
    geometry.attributes.position.needsUpdate = true;

    controls.update();
    composer.render();
}

// --- Start ---
init();
animate();

// --- Event Listeners ---
window.addEventListener('resize', () => {
    camera.aspect = window.innerWidth / window.innerHeight;
    camera.updateProjectionMatrix();
    renderer.setSize(window.innerWidth, window.innerHeight);
    composer.setSize(window.innerWidth, window.innerHeight);
});