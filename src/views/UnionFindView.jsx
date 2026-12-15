import { useMemo, useState } from 'react'
import Navbar from '../components/Navbar.jsx'

function createNodes(count) {
  return Array.from({ length: count }, (_, id) => ({
    id,
    x: 220 + Math.cos((id / count) * Math.PI * 2 - Math.PI / 2) * 155,
    y: 158 + Math.sin((id / count) * Math.PI * 2 - Math.PI / 2) * 105,
  }))
}

function rootOf(parent, node) {
  let root = node
  while (parent[root] !== undefined && parent[root] !== root) root = parent[root]
  return root
}

export default function UnionFindView({ onBack }) {
  const [nodeCount, setNodeCount] = useState(10)
  const [nodes, setNodes] = useState(() => createNodes(10))
  const [edges, setEdges] = useState([])
  const [parent, setParent] = useState(() => Array.from({ length: 10 }, (_, id) => id))
  const [from, setFrom] = useState('')
  const [to, setTo] = useState('')
  const [message, setMessage] = useState('Escribe dos nodos para unirlos')
  const [loading, setLoading] = useState(false)

  const colors = useMemo(() => nodes.map((node) => `hsl(${(rootOf(parent, node.id) * 137.5) % 360} 72% 70%)`), [nodes, parent])

  const changeNodeCount = (event) => {
    const count = Math.max(2, Math.min(30, Number(event.target.value) || 2))
    setNodeCount(count)
    setNodes(createNodes(count))
    setEdges([])
    setParent(Array.from({ length: count }, (_, id) => id))
    setFrom(''); setTo(''); setMessage(`${count} nodos preparados`)
  }

  const joinNodes = async (event) => {
    event.preventDefault()
    const first = Number(from), second = Number(to)
    if (!Number.isInteger(first) || !Number.isInteger(second) || first < 0 || second < 0 || first >= nodeCount || second >= nodeCount || first === second) {
      setMessage(`Indica dos nodos distintos entre 0 y ${nodeCount - 1}`)
      return
    }
    setLoading(true)
    try {
      const input = `${nodeCount}\n${edges.length}\n${edges.map(([u, v]) => `${u} ${v}`).join('\n')}${edges.length ? '\n' : ''}union ${first} ${second}\n`
      const response = await fetch('/api/union-find', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ input }) })
      const result = await response.json()
      if (!response.ok) throw new Error(result.error || 'Error del servidor C++')
      setParent(result.parent)
      setEdges((current) => [...current, [first, second]])
      setMessage(`Nodos ${first} y ${second} unidos correctamente`)
      setFrom(''); setTo('')
    } catch (error) { setMessage(error.message) } finally { setLoading(false) }
  }

  return <div className="app-shell"><Navbar title="Redes Eléctricas y Percolación" onBack={onBack} /><div className="simple-union-layout"><aside className="union-form-panel"><span className="eyebrow violet-text">EJERCICIO 01 / UNION-FIND</span><h1>Red eléctrica</h1><p className="panel-description">Crea nodos y une dos redes indicando sus números.</p><label className="field-label">Cantidad de nodos<input type="number" min="2" max="30" value={nodeCount} onChange={changeNodeCount} /></label><form onSubmit={joinNodes} className="join-form"><span className="form-title">Unir dos nodos</span><div className="join-inputs"><label>Nodo A<input type="number" min="0" max={nodeCount - 1} placeholder="0" value={from} onChange={(event) => setFrom(event.target.value)} /></label><span>→</span><label>Nodo B<input type="number" min="0" max={nodeCount - 1} placeholder="1" value={to} onChange={(event) => setTo(event.target.value)} /></label></div><button className="primary-button" type="submit" disabled={loading}>{loading ? 'Uniendo…' : 'Aceptar'}</button></form><p className="join-message">{message}</p><div className="status-card"><span className="status-label">ESTADO</span><strong><i /> {new Set(nodes.map((node) => rootOf(parent, node.id))).size} redes</strong><small>Cada conjunto tiene un color diferente</small></div></aside><section className="canvas-panel simple-union-canvas"><div className="canvas-heading"><div><span className="eyebrow">MAPA DE REDES ELÉCTRICAS</span><h2>Conexiones actuales</h2></div><span className="step-chip">{nodeCount} NODOS</span></div><div className="svg-stage union-map-stage"><svg viewBox="0 0 440 315" role="img" aria-label="Mapa de redes eléctricas"><defs><marker id="union-arrow" markerWidth="7" markerHeight="7" refX="5" refY="3" orient="auto"><path d="M0,0 L6,3 L0,6" fill="#70617f" /></marker></defs>{edges.map(([u, v], index) => <line className="union-edge" key={`${u}-${v}-${index}`} x1={nodes[u].x} y1={nodes[u].y} x2={nodes[v].x} y2={nodes[v].y} />)}{nodes.map((node) => <g className="map-node" key={node.id}><circle cx={node.x} cy={node.y} r="25" fill={colors[node.id]} /><text x={node.x} y={node.y + 5} textAnchor="middle">{node.id}</text></g>)}</svg><div className="canvas-legend"><span><i className="legend-dot violet-dot" /> Cada color = un conjunto</span><span><i className="legend-line" /> Unión realizada</span></div></div></section></div></div>
}
