/*
 * routes/auth.js
 * ------------------------------------------------------------
 * YOUR WORK: signup, login and backend password strength validation.
 *
 */

const express = require("express");
const router = express.Router();

const { users } = require("../data/dummyData");
const { checkPasswordStrength } = require("../utils/passwordStrength");

// get /api/auth/users
router.get("/users",(req,res)=>{
  const publicUsers=users.map(user=>({
    id:user.id,
    username: user.username,
    role: user.role
  }));

  res.status(200).json({
    users:publicUsers
  });
});
// TODO: POST /api/auth/password-strength

router.post("/password-strength", (req, res) => {
  const {password}=req.body || {};

  if (typeof password!=="string"){
    return res.status(400).json({
      error:"passowrd must be string"
    });
  }

  const result = checkPasswordStrength(password)
  res.status(200).json(result);
});

// TODO: POST /api/auth/signup

router.post("/signup", (req, res) => {
  const {username,password}=req.body||{};

  // checks username
  if (typeof username!=="string"||username.trim().length===0){
    return res.status(400).json({
      error :"username is required"
    });
  }

  const cleanusername=username.trim();

   //checks usernme lenght and allowed characters
  if(
    cleanusername.length<3||
    cleanusername.length>20||
    !/^[a-zA-Z0-9_]+$/.test(cleanusername)
  ){
    return res.status(400).json({
      error:"username must be 3-20 characters and contain only letters,numbers or underscore"
    });
  }

  //check if user name aalready exists
  const existinguser=users.find(
    user=> user.username.toLowerCase()===cleanusername.toLowerCase()

  );  
  if (existinguser){
    return res.status(409).json({
      error:"username is already taken"
    });
  }

  // check pass strength
  if (typeof password !=="string"||password.length===0){
    return res.status(400).json({
      error:"password is required"
    })
  }

  const result=checkPasswordStrength(password);
  if (result.strength==="weak"){
    return res.status(400).json({
      error:"password too weak",
      feedback:result.feedback
    });
  }

  // creates a new user
  const newuser={
    id:users.length>0
      ? Math.max(...users.map(user=>user.id))+1
      :1,
    username:cleanusername,
    role:"user",
    password:password

  };
  users.push(newuser)

  //return user info without pass
  res.status(201).json({
    id:newuser.id,
    username:newuser.username,
    role:newuser.role
  });

});


// TODO: POST /api/auth/login

router.post("/login", (req, res) => {
  const { username, password}=req.body || {};

  // validate input
  if(
    typeof username !=="string"||
    username.trim().length===0||
    typeof password!=="string"||
    password.length===0
  ){
    return res.status(400).json({
      error:"username and pasword are required"
    });
  }

  //find user
  const user =users.find(
    user=>user.username.toLowerCase()===username.trim().toLowerCase()

  );

  // check username and password
  if (!user || user.password!==password){
    return res.status(401).json({
      error:"invalid username or password"
    });
  }

  // successful login
  res.status(200).json({
    username:user.username,
    role:user.role
  });
});

module.exports = router;
