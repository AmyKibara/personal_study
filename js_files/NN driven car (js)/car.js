function lerp(A,B,t) {
    return A + (B-A)*t//t is 0, x=A, t is some percent, 
} 
class Sensors{//somethin.g wrong here
    constructor(car){
        this.car = car
        this.raycount = 3//sensor casts rays
        this.raylength = 100
        this.rayspread = Math.PI/4
        this.rays=[]
    }
    updater(){
        this.rays=[]
        for(let i=0; i<this.raycount; i++){
            const rayangle=lerp(this.rayspread/2, -this.rayspread/2, i/(this.raycount - 1))
            const start = {x_d:this.car.x, y_d:this.car.y}
            const end = {x_d:this.car.x-Math.sin(rayangle)*this.raylength, y_d:this.car.y-Math.cos(rayangle)*this.raylength}//scales it up
            this.rays.push([start,end])  
        }
    } 
    draw(ctx){
        for(let i =0; i<this.raycount; i++){
            ctx.beginPath()
            ctx.lineWidth=2
            ctx.strokeStyle = "yellow"
            ctx.moveTo(this.rays[i][0].x_d, this.rays[i][0].y_d)
            ctx.lineTo(this.rays[i][1].y_d, this.rays[i][1].y_d)
            ctx.stroke()
        } 
    }
}
class Road{
    constructor(x, width, laneCount=3){
        this.x = x
        this.width = width
        this.laneCount=laneCount
        this.left = x-width/2
        this.right= x+width/2
        const infinity = 10000000
        this.top = -infinity
        this.bottom = infinity
        const topLeft = {x:this.left, y:this.top}
        const topRight = {x:this.right, y:this.top}
        const bottomLeft = {x:this.left, y:this.bottom}
        const bottomRight = {x:this.right, y:this.bottom}
        this.borders=[
            [topLeft, bottomLeft],[topRight, bottomRight]
        ]
    }
    getLaneCentre(laneIndex){
        const laneWidth = this.width/this.laneCount
        return this.left + laneWidth/2 + Math.min(laneIndex,this.laneCount-1)*laneWidth
    }
    draw(ctx){
        ctx.lineWidth = 5
        ctx.strokeStyle = "yellow"
        for (let i = 1; i<=this.laneCount-1; i++){
            const x = lerp(this.left, this.right, i/this.laneCount)//linear interpolation, x values from left to right accoridng to percentage = i/lanecount
            ctx.setLineDash([20,20])
            ctx.beginPath()
            ctx.moveTo(x, this.top)
            ctx.lineTo(x, this.bottom)
            ctx.stroke()//draws a line
            //ctx.beginPath()
            // ctx.moveTo(this.right, this.top)
            // ctx.lineTo(this.right, this.bottom)
            // ctx.stroke()//draws a line
        }
        ctx.setLineDash([])
        this.borders.forEach(border=>{
            ctx.beginPath()
            ctx.moveTo(border[0].x, border[0].y)
            ctx.lineTo(border[1].x, border[1].y)
            ctx.stroke()
        })
    }    
}
class Controls{
    constructor(){
        this.forward = false
        this.left=false
        this.right=false
        this.reverse=false
        this.#myListeners()//# to show its a private fxn
    }
    #myListeners(){
        document.onkeydown=(event)=>{//same as saying document.onkeydown = function(event); executes this fxn when key is pressed; but using => points to the main this object, instead of this in only the fxn
           switch(event.key){
            case "ArrowLeft": 
                this.left=true
                break
            case "ArrowRight": 
                this.right=true
                break
            case "ArrowUp": 
                this.forward=true
                break
            case "ArrowDown": 
                this.reverse=true
                break
           }
           //console.table(this)//gives a table of these values
        }
        document.onkeyup=(event)=>{//on key release
           switch(event.key){
            case "ArrowLeft": 
                this.left=false
                break
            case "ArrowRight": 
                this.right=false
                break
            case "ArrowUp": 
                this.forward=false
                break
            case "ArrowDown": 
                this.reverse=false
                break
           }
        }
    }
}
class Car_class{
    constructor(x,y,width, height){
        this.x = x
        this.y = y
        this.w = width
        this.h = height //origin and size of the car
        this.sensor = new Sensors(this)
        this.control = new Controls()
        this.speed= 0
        this.acceleration = 0.2
        this.maxSpeed = 3
        this.friction = 0.05
        this.angle = 0
    }
    update(){
        this.#move()
        this.sensor.updater()
        
    }
    #move(){
        if (this.control.forward){
            //this.speed += 2
            this.speed += this.acceleration//now it just moves without stopping, either up or down
            console.log(this.speed)
        }
        if (this.control.reverse){
            //this.speed -= 2
            this.speed -= this.acceleration
            console.log(this.speed)
        }
        if(this.speed > this.maxSpeed){
            this.speed = this.maxSpeed//capping value//max forward speed to 3..but its 3.15
            
        }
        if (this.speed <-this.maxSpeed/2){//-ve sign for reversing
            this.speed = -this.maxSpeed/2 
        }
        if (this.speed>0){
            this.speed -= this.friction//friction reduces speed
        }
        if (this.speed<0){
            this.speed += this.friction
        }
        if(Math.abs(this.speed)<this.friction){
            this.speed=0//stops car from moving completely, coz apparently the friction kinda mkaes it move just a bit
        }
        if (this.speed != 0){
            const flip = this.speed>0?1:-1//value of flipis 1 or -1 depending on speed =ve for moving forward, leaves direction intact, -ve when reversing, changes direction
            if (this.control.right){
            //this.x += 2
            this.angle -= 0.03*flip//like unit circle, rotated by 90 anti-clockwise, such that 0 is up
            }
            if (this.control.left){
            //this.x -= 2 
            this.angle += 0.03*flip     
            }
        }
        this.x -= Math.sin(this.angle)*this.speed 
        this.y -= Math.cos(this.angle)*this.speed//now it goes in desired direction
    }
    draw(ctx){
        ctx.save()
        ctx.translate(this.x, this.y)//uh..starts a this point
        ctx.rotate(-this.angle)//simple rottion about a point, doesnt move up n down
        ctx.beginPath()
        ctx.rect(-this.w/2,-this.h/2, this.w, this.h)//positions it at centre
        ctx.fill()//draws a rectangle
        ctx.restore()//stops infinite series of rotation
        this.sensor.draw(ctx)
    } 
}

 
//Main
const canvas = document.getElementById("myCanvas")
canvas.width=300;
const drawingContext = canvas.getContext("2d")
const road = new Road(canvas.width/2, canvas.width*0.9)//leaves margin
const myCar = new Car_class(road.getLaneCentre(1),250,30,50)//location, width, height in px
//myCar.draw(drawingContext)-works just fine whenthis one isnt here
animate()

function animate(){
    myCar.update()//my mover fxn
    canvas.height = window.innerHeight;//adapts canvas too...over n over
    drawingContext.save()
    drawingContext.translate(0,-myCar.y+canvas.height*0.7)
    road.draw(drawingContext)
    myCar.draw(drawingContext)//draws car over n over..otherwise its just drawn once
    drawingContext.restore()
    requestAnimationFrame(animate)//calls the animate method over n over giving illusion of movemt
}



