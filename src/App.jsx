import { useState } from 'react'
import HomeMenu from './views/HomeMenu.jsx'
import UnionFindView from './views/UnionFindView.jsx'
import Antennas5GView from './views/Antennas5GView.jsx'
import GpsRoutingView from './views/GpsRoutingView.jsx'

const views = { union: UnionFindView, antennas: Antennas5GView, gps: GpsRoutingView }

export default function App() {
  const [activeView, setActiveView] = useState(null)
  if (!activeView) return <HomeMenu onSelect={setActiveView} />
  const ActiveView = views[activeView]
  return <ActiveView onBack={() => setActiveView(null)} />
}
