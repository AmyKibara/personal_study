//Interpolation
function lerp(a,b,t){
    return a + (b-a)*t//returns a value that lies between a and b; if a=0, b=10, t=1/2, then 0+10/2=5..returns only one value; 0,100,0.25=25; 10,40 10 + 30 *t
}
//Sensor intersections
function getIntersection(A, B, C, D){
    const tTop = (D.x-C.x)*(A.y-C.y) - (D.y-C.y)*(A.x-C.x)
    const uTop = (C.y-A.y)*(A.x-B.x) - (C.x - A.x)*(A.y-B.y)
    const bottom = (D.y-C.y)*(B.x-A.x) - (D.x-C.x)*(B.y-A.y)
    if(bottom !=0){
        const t = tTop/bottom
        const u = uTop/bottom
        if(t>=0 && t<=1 && u>=0 && u<=1){
            return{
                x:lerp(A.x, B.x, t),
                y:lerp(A.y, B.y, t),
                offset:t
            }
        }
    }
    return null
}
function car_intersect(car_poly, border_line){
    for (let i = 0; i<car_poly.length; i++){
        for (let j = 0; j<border_line.length; j++){
            const connect = getIntersection(car_poly[i], car_poly[(i+1)%car_poly.length], border_line[j], border_line[(j+1)%border_line.length])
            if (connect){
                return true
            }
        }
    }
    return false;
}
//Sensors
class my_sensors{
    constructor(object){
        this.car_obj = object
        this.rayscount = 5
        this.rayslength = 200
        this.spread = Math.PI/4//PI*2 is cool for 360
        this.myrays=[]
        this.readings = []
    }
    sensor_updator(borders, traffic){
        this.#rays_cast()
        this.readings=[]
        for (let i=0; i<this.myrays.length; i++){
            this.readings.push(
                this.#get_reading(this.myrays[i],borders, traffic)
            )
        }
    }
    #get_reading(ray, borders, traffic){
        let contact_point = []
        for(let i=0; i<borders.length; i++){
            const point = getIntersection(ray[0], ray[1], borders[i][0], borders[i][1])
            if(point){
                contact_point.push(point)
            }
        }
        for (let i=0; i<traffic.length; i++){
            const not_car = traffic[i].car_polygon
            for (let j=0; j<not_car.length; j++){
                const intersect = getIntersection(ray[0], ray[1], not_car[j], not_car[(j+1)%not_car.length])
                if (intersect){
                    contact_point.push(intersect)
                }
            }
        }
        if (contact_point.length==0){
            return null;
        }else{
            const offsets = contact_point.map(e=>e.offset)
            const min_offset = Math.min(...offsets)//...spreads array values..coz min doesnt use an array
            return contact_point.find(e=>e.offset==min_offset)
        }
    }
    #rays_cast(){
        this.myrays=[]
        for(let i=0; i<this.rayscount; i++){
            const ray_angle = lerp(this.spread/2, -this.spread/2, this.rayscount==1?0.5:i/(this.rayscount-1)) + this.car_obj.rotangle//if raycount is 2, return half, else just do raycount -1
            const start_pt = {x:this.car_obj.x_org, y:this.car_obj.y_org}
            const end_pt = {x:this.car_obj.x_org - Math.sin(ray_angle)*this.rayslength, y:this.car_obj.y_org - Math.cos(ray_angle)*this.rayslength}
            this.myrays.push([start_pt, end_pt])//start n end for each ray
        }
    }
    sensor_draw(ctx){
        for (let i=0; i<this.rayscount; i++){
            let end = this.myrays[i][1]
            if(this.readings[i]){
                end = this.readings[i]
            }
            ctx.beginPath()
            ctx.lineWidth = 2
            ctx.strokeStyle="lime"
            ctx.moveTo(this.myrays[i][0].x, this.myrays[i][0].y)
            ctx.lineTo(end.x, end.y)
            ctx.stroke()
            ctx.beginPath()
            ctx.lineWidth = 2
            ctx.strokeStyle="red"
            ctx.moveTo(this.myrays[i][1].x, this.myrays[i][1].y)
            ctx.lineTo(end.x, end.y)
            ctx.stroke()
        }
    }
}
//AI
class NNtwrk{
    constructor(neuron_count){
        this.levels = []
        for(let i=0; i<neuron_count.length-1; i++){
            this.levels.push(new Level(neuron_count[i], neuron_count[i+1]))
        }
    }
    static net_forwarder(given_inputs, network){
        let out_nf = Level.forwarder(given_inputs, network.levels[0])
        for (let i=1; i<network.levels.length; i++){
            out_nf = Level.forwarder(out_nf, network.levels[i])
        }
        return out_nf
    }
    static mutate(network, amount=1){
        network.levels.forEach(level=>{
            for(let i=0; i<level.bias.length;i++){
                level.bias[i]= lerp(level.bias[i], Math.random()*2-1, amount)
            }
            for(let i=0; i<level.weights.length; i++){
                for(let j=0; j<level.weights[i].length; j++){
                    level.weights[i][j]=lerp(level.weights[i][j], Math.random()*2-1, amount)
                }
            }
        } 
        )
    }
}
class Level{
    constructor(input_n, output_n){
        this.ins = new Array(input_n)
        this.outs = new Array(output_n)
        this.bias = new Array(output_n)
        this.weights =[]
        for(let i=0; i<input_n; i++){
            this.weights[i] = new Array(output_n)
        }
        Level.#randomizer(this)
    }
    static #randomizer(level){
        for(let i=0; i<level.ins.length; i++){
            for (let j=0; j<level.outs.length; j++){
                level.weights[i][j] = Math.random()*2-1//math.random btwn 0 and 1
            }
        }
        for(let i=0; i<level.bias.length; i++){
                level.bias[i] = Math.random()*2-1//math.random btwn 0 and 1
        }
    }
    static forwarder(present_inputs, level){
        for(let i=0; i<level.ins.length; i++){
            level.ins[i] = present_inputs[i]
        }
        for(let i=0; i<level.outs.length; i++){
           let sum = 0
           for (let j=0; j<level.ins.length; j++){
            sum += level.ins[j]*level.weights[j][i]
           }
           if (sum>level.bias[i]){
            level.outs[i] = 1
           }else{
            level.outs[i]=0
           }
        }
        return level.outs
    }
}
//Controls
class my_Controls{
constructor(owner){
    this.forward = false
    this.reverse = false
    this.left_steer = false
    this.right_steer = false
    switch(owner){
        case "MYCAR":
            this.#my_listeners(); break;
        case "NOTCAR":
            this.forward = true; break;
    }
    
    
}
#my_listeners(){
    window.addEventListener("keydown", (event)=>{
        switch(event.key){
            case "ArrowLeft":this.left_steer=true; break; 
            case "ArrowRight":this.right_steer=true; break; 
            case "ArrowUp":this.forward=true; break; 
            case "ArrowDown":this.reverse=true; break; 
        }
    })
    window.addEventListener("keyup", (event)=>{ //on key up gonna execute this fxn; pointing to this instances in entire class
        switch(event.key){
            case "ArrowLeft":this.left_steer=false; break; 
            case "ArrowRight":this.right_steer=false; break; 
            case "ArrowUp":this.forward=false; break; 
            case "ArrowDown":this.reverse=false; break; 
        }
    })
}
}
//Road
class new_Road{
    constructor (w_start, w_end, lanecount = 3){
        this.w_start=w_start//150
        this.w_end = w_end//270
        this.lanecount = lanecount
        const infinity = 1000000
        this.top_level = -infinity 
        this.bottom_level = infinity //y increases downwards
        this.left_end = w_start - w_end/2 //150 - 135 = 15
        this.right_end = w_start + w_end/2// 150 + 135 = 285; leaves margin of 15 on either side
        const top_left = {x:this.left_end, y:this.top_level}//let x be left_end, y be top level; 4 times to define the endpoints of the road
        const top_right = {x:this.right_end, y:this.top_level}//285,-100000
        const bottom_left = {x:this.left_end, y:this.bottom_level}
        const bottom_right = {x:this.right_end, y:this.bottom_level}
        this.borders=[[top_left, bottom_left], [top_right, bottom_right]]//grouped together to form the 2 borders
    }
    lanecentre(i){
        const lanewidth = this.w_end/this.lanecount//width of one lane
        return this.left_end + lanewidth/2 + Math.min(i, this.lanecount-1)*lanewidth
    }
    drawing_fxn(ctx){
        ctx.lineWidth = 5
        ctx.strokeStyle = "black"
        for(let i=1; i<this.lanecount; i++){
            const lane_line = lerp(this.left_end, this.right_end, i/this.lanecount)//i=0; line at leftendstart; i=1..percent is 1/3 * diff; starts at 1 to ignore borders
            ctx.setLineDash([20,30])
            ctx.beginPath()
            ctx.moveTo(lane_line, this.top_level)//start
            ctx.lineTo(lane_line, this.bottom_level)//end
            ctx.stroke()
        }
        ctx.setLineDash([])
        this.borders.forEach(i => {
            ctx.beginPath()
            ctx.moveTo(i[0].x, i[0].y)//start 
            ctx.lineTo(i[1].x, i[1].y)//end
            ctx.stroke()
        });
    }
}
//Car
class myCar{
constructor(x,y,w,h,owner, max_speed){
    this.x_org = x
    this.y_org = y
    this.width = w
    this.height = h
    if (owner != "NOTCAR"){
        this.carsensors = new my_sensors(this)
        this.car_brain = new NNtwrk([this.carsensors.rayscount, 6,4])
    }
    this.ai_brain = owner=="MYCAR"
    this.car_controls = new my_Controls(owner)
    this.car_speed=0
    this.addspeed = 0.1
    this.maxspeed = max_speed
    this.frictionloss = 0.05
    this.rotangle = 0;
    this.damaged= false;
    
    
}
update_fxn(road_borders, car_traffic){
    if (!this.damaged){
        this.#moving_fxn()
        this.car_polygon = this.#create_polygon()
        this.damaged= this.#sense_damage(road_borders, car_traffic)
    }
    if(this.carsensors){
        this.carsensors.sensor_updator(road_borders, car_traffic)
        const offsets = this.carsensors.readings.map(s=>s==null?0:1-s.offset)
        const outs = NNtwrk.net_forwarder(offsets, this.car_brain)
        if(this.ai_brain){
            this.car_controls.forward = outs[0]
            this.car_controls.left_steer = outs[1]
            this.car_controls.right_steer = outs[2]
            this.car_controls.reverse = outs[3]
        }
    }
    

}
#sense_damage(borders, traffic){
    for (let i=0; i<borders.length; i++){
        if(car_intersect(this.car_polygon, borders[i])){
            return true
        }
    }
    for (let i=0; i<traffic.length; i++){
        if(car_intersect(this.car_polygon, traffic[i].car_polygon)){
            return true
        }
    }
    return false
}
#create_polygon(){
    const car_points=[]
    const car_radius = Math.hypot(this.width, this.height)/2
    const alpha_angle = Math.atan2(this.width, this.height)
    car_points.push({x:this.x_org - Math.sin(this.rotangle- alpha_angle)*car_radius, y:this.y_org - Math.cos(this.rotangle - alpha_angle)*car_radius})
    car_points.push({x:this.x_org - Math.sin(this.rotangle + alpha_angle)*car_radius, y:this.y_org - Math.cos(this.rotangle + alpha_angle)*car_radius})
    car_points.push({x:this.x_org - Math.sin(Math.PI + this.rotangle - alpha_angle)*car_radius, y:this.y_org - Math.cos(Math.PI + this.rotangle - alpha_angle)*car_radius})
    car_points.push({x:this.x_org - Math.sin(Math.PI + this.rotangle + alpha_angle)*car_radius, y:this.y_org - Math.cos(Math.PI + this.rotangle + alpha_angle)*car_radius})
    return car_points
}
#moving_fxn(){
    if(this.car_controls.forward){
        this.car_speed += this.addspeed
    }if(this.car_controls.reverse){
        this.car_speed -= this.addspeed//makes reversing speed -ve
    }
    if(this.car_speed>this.maxspeed){
        this.car_speed = this.maxspeed//max forward
    }if(this.car_speed < -this.maxspeed/2){
        this.car_speed = -this.maxspeed/2//max reverse
    }
    if(this.car_speed > 0){
        this.car_speed -= this.frictionloss
    }if(this.car_speed < 0){
        this.car_speed += this.frictionloss
    }
    if(Math.abs(this.car_speed)<this.frictionloss){
        this.car_speed = 0
    }
    if(this.car_speed !=0){//to turn only when moving
        const flipper = this.car_speed>0?1:-1
        if(this.car_controls.right_steer){
            this.rotangle -= 0.03*flipper
        }
        if(this.car_controls.left_steer){
            this.rotangle += 0.03*flipper
        }
        this.x_org -= Math.sin(this.rotangle)*this.car_speed
        this.y_org -= Math.cos(this.rotangle)*this.car_speed
    }
}
car_draw(ctx, color, draw_sensor=false){
    if(this.damaged){
        ctx.fillStyle = "pink"
    }else{
        ctx.fillStyle = color
    }
    ctx.beginPath()
    ctx.moveTo(this.car_polygon[0].x, this.car_polygon[0].y)
    for (let i = 1; i<this.car_polygon.length; i++){
        ctx.lineTo(this.car_polygon[i].x, this.car_polygon[i].y)
    }
    ctx.fill()
    if(this.carsensors && draw_sensor){
        this.carsensors.sensor_draw(ctx)
    }
    
}
}

function generateCars(N){
    const train_cars = []
    for (let i=1; i<N; i++){
        train_cars.push(new myCar(road.lanecentre(1),400, 30, 50, "MYCAR", 4))
    }
    return train_cars
}


//Canvas
const canvas = document.getElementById("myCanvas")
canvas.tabIndex = 0
canvas.focus()
canvas.width = 300
const ctx = canvas.getContext("2d")
const road = new new_Road(canvas.width/2, canvas.width*0.9)
const train_cars = generateCars(1000)//origin x y, width, height
const traffic = [new myCar(road.lanecentre(1),100, 30, 50, "NOTCAR", 2), new myCar(road.lanecentre(0),-300, 30, 50, "NOTCAR", 2), new myCar(road.lanecentre(2),-300, 30, 50, "NOTCAR", 2), new myCar(road.lanecentre(0),-500, 30, 50, "NOTCAR", 2), new myCar(road.lanecentre(1),-500, 30, 50, "NOTCAR", 2), new myCar(road.lanecentre(1),-700, 30, 50, "NOTCAR", 2), new myCar(road.lanecentre(2),-800, 30, 50, "NOTCAR", 2)]
let best_car = train_cars[0]

function save(){
    localStorage.setItem("best_ai", JSON.stringify(best_car.ai_brain))
    console.log("saved")
}
function discard(){
    localStorage.removeItem("best_ai")
}
if(localStorage.getItem("best_ai")){
    for(let i=0; i<train_cars.length; i++){
        train_cars[i].ai_brain = JSON.parse(localStorage.getItem("best_ai"))
        if (i!=0){
            NNtwrk.mutate(train_cars[i].car_brain, 0.1)
        }
    }
    
}
animator()
function animator(){
    for (let i=0; i<traffic.length; i++){
        traffic[i].update_fxn(road.borders, [])
    }
    for (let i =0; i<train_cars.length; i++){
        train_cars[i].update_fxn(road.borders, traffic)
    }
    best_car = train_cars.find(c=>c.y_org==Math.min(...train_cars.map(c=>c.y_org)))
    canvas.height = window.innerHeight
    ctx.save()
    ctx.translate(0, -best_car.y_org+canvas.height*0.7)//moves the canvas
    road.drawing_fxn(ctx)
    for (let i=0; i<traffic.length; i++){
        traffic[i].car_draw(ctx, "orange")
    }
    ctx.globalAlpha = 0.2
    for (let i =0; i<train_cars.length; i++){
        train_cars[i].car_draw(ctx, "blue")
    }
    ctx.globalAlpha = 1
    best_car.car_draw(ctx, "blue", true)
    ctx.restore()
    requestAnimationFrame(animator)
}

